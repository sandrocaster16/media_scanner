#include <iostream>
#include <algorithm>
#include <mutex>

#include "MediaScanner.h"

namespace fs = std::filesystem;

MediaScanner::MediaScanner(const std::string& directory)
    : root_dir(directory)
{
    results["audio"] = nlohmann::json::array();
    results["video"] = nlohmann::json::array();
    results["images"] = nlohmann::json::array();
}

void MediaScanner::scan(){
    nlohmann::json new_results;
    new_results["audio"] = nlohmann::json::array();
    new_results["video"] = nlohmann::json::array();
    new_results["images"] = nlohmann::json::array();

    try{
        if(!fs::exists(root_dir) || !fs::is_directory(root_dir)){
            std::cerr<<"Directory does not exist: "<<root_dir<<'\n';
            return;
        }

        for(const auto& entry : fs::recursive_directory_iterator(root_dir, fs::directory_options::skip_permission_denied)){
            if(entry.is_regular_file()){
                std::string ext = entry.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
                std::string filename = entry.path().filename().string();

                if(is_audio(ext)){
                    new_results["audio"].push_back(filename);
                }
                else if(is_video(ext)){
                    new_results["video"].push_back(filename);
                }
                else if(is_image(ext)){
                    new_results["images"].push_back(filename);
                }
            }
        }

        mutex.lock();
        results = std::move(new_results);
        mutex.unlock();
    }
    catch(const std::exception& e){
        std::cerr<<"Error during scan: "<<e.what()<<'\n';
    }
}

nlohmann::json MediaScanner::get_results_json(){
    std::shared_lock lock(mutex);
    return results;
}

bool MediaScanner::is_audio(const std::string& ext) const {
    return (MediaConfig::audio.find(ext) != MediaConfig::audio.end());
}

bool MediaScanner::is_video(const std::string& ext) const {
    return (MediaConfig::video.find(ext) != MediaConfig::video.end());
}

bool MediaScanner::is_image(const std::string& ext) const {
    return (MediaConfig::images.find(ext) != MediaConfig::images.end());
}
