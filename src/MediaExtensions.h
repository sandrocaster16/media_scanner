#ifndef MEDIA_EXTENSIONS_H
#define MEDIA_EXTENSIONS_H

#include <set>
#include <string>

namespace MediaConfig{
    const std::set<std::string> audio = {
        ".mp3",
        ".wav",
        ".ogg",
        ".flac",
        ".aac",
        ".m4a"
    };

    const std::set<std::string> video = {
        ".mp4",
        ".avi",
        ".mkv",
        ".mpg",
        ".mpeg",
        ".mov",
        ".wmv"
    };

    const std::set<std::string> images = {
        ".jpg",
        ".jpeg",
        ".png",
        ".gif",
        ".bmp",
        ".webp",
        ".svg"
    };
}

#endif // MEDIA_EXTENSIONS_H