#include "SongCollection.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <stdexcept> 
#include <iostream>
#include <numeric>

namespace seneca {

    std::string trim(const std::string& str) {
        auto start = str.find_first_not_of(" \t\n\r");
        auto end = str.find_last_not_of(" \t\n\r");
        return (start == std::string::npos || end == std::string::npos) ? "" : str.substr(start, end - start + 1);
    }

    bool SongCollection::is_number(const std::string& s) {
        return !s.empty() && std::all_of(s.begin(), s.end(), ::isdigit);
    }

    SongCollection::SongCollection(const std::string& filename) {
        std::ifstream file(filename);
        if (!file)
        {
            throw std::runtime_error("Cannot open file: " + filename);
        }

        std::string line;
        while (getline(file, line))
        {
            Song song;
            song.title = trim(line.substr(0, 25));
            song.artist = trim(line.substr(25, 25));
            song.album = trim(line.substr(50, 25));
            song.releaseYear = line.substr(75, 5).find_first_not_of(" ") != std::string::npos ? std::stoi(line.substr(75, 5)) : 0;
            song.length = std::stoi(line.substr(80, 5));
            song.m_price = std::stod(line.substr(85, 5));
            songs.push_back(song);
        }
    }


    void SongCollection::display(std::ostream& out) const {
        std::for_each(songs.begin(), songs.end(), [&out](const Song& song) {
            out << song << std::endl; 
            });

        auto totalPlayTime = std::accumulate(songs.begin(), songs.end(), 0, [](int sum, const Song& song) {
            return sum + song.length;
            });

        int hours = totalPlayTime / 3600;
        int minutes = (totalPlayTime % 3600) / 60;
        int seconds = totalPlayTime % 60;

        out << std::setw(89) << std::setfill('-') << '\n' << std::setfill(' ');

        out << "| " << std::setw(77) << std::right << "Total Listening Time: "
            << hours << ":" << std::setw(2) << std::setfill('0') << minutes << ":"
            << std::setw(2) << std::setfill('0') << seconds << " |" << std::endl;

        
    }

    std::ostream& operator<<(std::ostream& out, const Song& song) {
        out << "| " << std::left << std::setw(20) << song.title
            << " | " << std::setw(15) << song.artist
            << " | " << std::setw(20) << song.album 
            << " | " << std::right << std::setw(6) << (song.releaseYear > 0 ? std::to_string(song.releaseYear) : "")
            << " | " << song.length / 60 << ":" << std::setfill('0') << std::setw(2) << song.length % 60 << std::setfill(' ')
            << " | " << std::fixed << std::setprecision(2) << song.m_price << " |";
    
        return out;
    }

    void SongCollection::sort(const std::string& fieldName) {
        if (fieldName == "title")
        {
            std::sort(songs.begin(), songs.end(), [](const Song& a, const Song& b) {
                return a.title < b.title;
                });
        }
        else if (fieldName == "album")
        {
            std::sort(songs.begin(), songs.end(), [](const Song& a, const Song& b) {
                return a.album < b.album;
                });
        }
        else if (fieldName == "length")
        {
            std::sort(songs.begin(), songs.end(), [](const Song& a, const Song& b) {
                return a.length < b.length;
                });
        }
    }

    void SongCollection::cleanAlbum() {
        std::for_each(songs.begin(), songs.end(), [](Song& song) {
            if (song.album == "[None]") song.album.clear(); 
            });
    }

    bool SongCollection::inCollection(const std::string& artistName) const {
        return std::any_of(songs.begin(), songs.end(), [&artistName](const Song& song) {
            return song.artist == artistName;
            });
    }

    std::list<Song> SongCollection::getSongsForArtist(const std::string& artistName) const {
        std::list<Song> artistSongs;
        std::copy_if(songs.begin(), songs.end(), std::back_inserter(artistSongs), [&artistName](const Song& song) {
            return song.artist == artistName;
            });
        return artistSongs;
    }
} 
