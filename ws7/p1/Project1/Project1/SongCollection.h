#ifndef SENECA_SONGCOLLECTION_H
#define SENECA_SONGCOLLECTION_H

#include <iostream>
#include <string>
#include <vector>
#include <list>

namespace seneca {

    struct Song {
        std::string artist;
        std::string title;
        std::string album;
        double m_price;
        int releaseYear;
        int length;
    };

    class SongCollection {
        std::vector<Song> songs;
        bool is_number(const std::string& s);
    public:
        explicit SongCollection(const std::string& filename);
        void display(std::ostream& out) const;
        void sort(const std::string& fieldName);
        void cleanAlbum();
        bool inCollection(const std::string& artistName) const;
        std::list<Song> getSongsForArtist(const std::string& artistName) const;
    };

    std::ostream& operator<<(std::ostream& out, const Song& theSong);


} 

#endif // SENECA_SONGCOLLECTION_H
