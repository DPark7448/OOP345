#include <algorithm>
#include <iostream>
#include <fstream>
#include "LineManager.h"
#include "Workstation.h"

namespace seneca {
    LineManager::LineManager(const std::string& file, const std::vector<Workstation*>& stations) {
        std::fstream inFile(file);

        if (inFile.is_open())
        {
            std::string buffer;

            while (std::getline(inFile, buffer))
            {
                size_t delim = buffer.find('|');
                std::string stationName = buffer.substr(0, delim); 

                auto it = std::find_if(stations.begin(), stations.end(), [&](const Workstation* station) {
                    return station->getItemName() == stationName;
                    });

                if (it != stations.end())
                {
                    if (delim != std::string::npos)
                    { 
                        std::string nextName = buffer.substr(delim + 1);
                        auto nextIt = std::find_if(stations.begin(), stations.end(), [&](const Workstation* station) {
                            return station->getItemName() == nextName;
                            });

                        if (nextIt != stations.end())
                        {
                            (*it)->setNextStation(*nextIt);
                        }
                    }

                    if (std::find(m_activeLine.begin(), m_activeLine.end(), *it) == m_activeLine.end())
                    {
                        m_activeLine.push_back(*it);
                    }
                }
            }

            m_firstStation = *std::find_if(stations.begin(), stations.end(), [&](Workstation* station) {
                return std::none_of(stations.begin(), stations.end(), [&](Workstation* other) {
                    return other->getNextStation() == station;
                    });
                });

            m_cntCustomerOrder = g_pending.size();
        }
    }
    bool LineManager::run(std::ostream& os) {
        static size_t iteration = 0;
        os << "Line Manager Iteration: " << ++iteration << std::endl;

        if (!g_pending.empty())
        {
            *m_firstStation += std::move(g_pending.front());
            g_pending.pop_front();
        }

        for (auto& station : m_activeLine)
        {
            station->fill(os);
        }

        for (auto& station : m_activeLine)
        {
            station->attemptToMoveOrder();
        }

        return g_completed.size() + g_incomplete.size() == m_cntCustomerOrder;
    }


    void LineManager::reorderStations() {
        std::vector<Workstation*> orderedStations;
        orderedStations.reserve(m_activeLine.size());

        Workstation* currentStation = m_firstStation;
        while (currentStation != nullptr)
        {
            orderedStations.push_back(currentStation);

            
            auto it = std::find_if(m_activeLine.begin(), m_activeLine.end(), [currentStation](Workstation* ws) {
                return ws == currentStation->getNextStation();
                });

            if (it != m_activeLine.end())
            {
               
                currentStation = *it;
            }
            else
            {
                currentStation = nullptr;
            }
        }
        m_activeLine = std::move(orderedStations);
    }


    void LineManager::display(std::ostream& os) const {
        for (const auto* station : m_activeLine)
        {
            station->display(os);
        }
    }

}