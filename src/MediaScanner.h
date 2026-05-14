#ifndef MEDIA_SCANNER_H
#define MEDIA_SCANNER_H

#include <string>
#include <vector>
#include <set>
#include <shared_mutex>
#include <filesystem>
#include <nlohmann/json.hpp>

#include "MediaExtensions.h"

class MediaScanner{
private:
    std::string root_dir;
    nlohmann::json results;
    std::shared_mutex mutex;

    bool is_audio(const std::string& ext) const;
    bool is_video(const std::string& ext) const;
    bool is_image(const std::string& ext) const;

public:
    MediaScanner(const std::string& directory);

    void scan();
    nlohmann::json get_results_json();
};

#endif // MediaScanner