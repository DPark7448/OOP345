#include <iostream>
#include <fstream>
#include <string>
#include "TreasureMap.h"
#include <vector>
#include <thread>
#include <future>
#include <functional>
#include <numeric>

namespace seneca {

    size_t digForTreasure(const std::string& str, char mark) {
        size_t cnt = 0;
        for (auto& x : str)
        {
            if (x == mark)
            {
                cnt++;
            }
        }
        return cnt;
    }

    TreasureMap::TreasureMap(const char* filename) {
        std::fstream fin(filename);
        if (fin)
        {
            fin >> rows;
            fin.ignore();
            map = new std::string[rows];
            size_t idx = 0;
            while (fin)
            {
                getline(fin, map[idx]);
                idx++;
            }
            colSize = map[0].length();
        }
        else
        {
            throw std::string(filename) + " cannot be opened";
        }
    }

    TreasureMap::~TreasureMap() {
        delete[] map;
    }

    std::ostream& TreasureMap::display(std::ostream& os) const {
        if (map)
        {
            for (size_t i = 0; i < rows; ++i)
            {
                os << map[i] << std::endl;
            }
        }
        else
            os << "The map is empty!" << std::endl;
        return os;
    }

    void TreasureMap::enscribe(const char* filename) {
        std::ofstream fout(filename, std::ios::binary);
        if (!fout) throw std::string("Unable to open file for writing: ") + filename;

        fout.write(reinterpret_cast<const char*>(&rows), sizeof(rows));
        fout.write(reinterpret_cast<const char*>(&colSize), sizeof(colSize));

        for (size_t i = 0; i < rows; ++i)
        {
            fout.write(map[i].c_str(), map[i].size());
        }

        fout.close();
        if (!fout.good()) throw std::string("Error occurred while writing to file: ") + filename;
    }

    void TreasureMap::recall(const char* filename) {
        std::ifstream fin(filename, std::ios::binary);
        if (!fin) throw std::string("Unable to open file for reading: ") + filename;

        clear(); 

        fin.read(reinterpret_cast<char*>(&rows), sizeof(rows));
        fin.read(reinterpret_cast<char*>(&colSize), sizeof(colSize));

        map = new std::string[rows];

        for (size_t i = 0; i < rows; ++i)
        {
            map[i].resize(colSize);
            fin.read(&map[i][0], colSize);
        }

        fin.close();
        if (!fin.good()) throw std::string("Error occurred while reading from file: ") + filename;
    }



    void TreasureMap::clear() {
        delete[] map;
        map = nullptr;
        rows = 0;
        colSize = 0;
    }

    size_t TreasureMap::findTreasure(char mark) {
        const size_t threadCount = 4; 
        std::vector<std::packaged_task<size_t()>> tasks(threadCount);
        std::vector<std::future<size_t>> futures(threadCount);
        std::vector<std::thread> threads(threadCount);

        size_t rowsPerThread = rows / threadCount;
        size_t extraRows = rows % threadCount; 

        for (size_t i = 0; i < threadCount; ++i)
        {
            size_t startRow = i * rowsPerThread;
            size_t endRow = startRow + rowsPerThread - 1;
            if (i == threadCount - 1)
            {
                endRow += extraRows;
            }

            std::string partitionedMapData;
            for (size_t row = startRow; row <= endRow; ++row)
            {
                partitionedMapData += map[row];
            }

            auto boundTask = std::bind(&seneca::digForTreasure, partitionedMapData, mark);

            tasks[i] = std::packaged_task<size_t()>(boundTask);

            futures[i] = tasks[i].get_future();

            threads[i] = std::thread(std::move(tasks[i]));
        }

        for (auto& t : threads)
        {
            if (t.joinable())
            {
                t.join();
            }
        }

        size_t totalTreasures = 0;
        for (auto& f : futures)
        {
            totalTreasures += f.get();
        }

        return totalTreasures;
    }
}