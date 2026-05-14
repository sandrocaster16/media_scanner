#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <httplib.h>

#include "MediaScanner.h"

void print_help(const char* prog_name){
    std::cout<<"Usage: "<<prog_name<<"[-d <directory>] [-i <interval_seconds>]\n";
    std::cout<<"  -d, --dir      Directory to scan (default: current user's home)\n";
    std::cout<<"  -i, --interval Scanning interval in seconds (default: 60)\n";
}

int main(int argc, char* argv[]){
    std::string directory = std::getenv("HOME");
    int interval = 60;

    for(int i=1; i<argc; ++i){
        std::string arg = argv[i];

        if((arg == "-d" || arg == "--dir") && i+1 < argc){
            directory = argv[++i];
        }
        else if((arg == "-i" || arg == "--interval") && i+1 < argc){
            interval = std::stoi(argv[++i]);
        }
        else if(arg == "-h" || arg == "--help"){
            print_help(argv[0]);
            return 0;
        }
    }

    std::cout<<"Scanning directory: "<<directory<<'\n';
    std::cout<<"Interval: "<<interval<<" seconds\n";

    MediaScanner scanner(directory);
    scanner.scan();

    std::thread worker([&scanner, interval](){
        while(true){
            std::this_thread::sleep_for(std::chrono::seconds(interval));
            std::cout<<"Performing scheduled scan...\n";
            scanner.scan();
        }
    });
    worker.detach();

    httplib::Server svr;

    svr.Get("/media_files", [&](const httplib::Request&, httplib::Response& res){
        auto json_data = scanner.get_results_json();
        res.set_content(json_data.dump(), "application/json");
    });

    std::cout<<"Server started at http://localhost:1234/media_files\n";
    if(!svr.listen("0.0.0.0", 1234)){
        std::cerr<<"Failed to start HTTP server on port 1234\n";
        return 1;
    }

    return 0;
}
