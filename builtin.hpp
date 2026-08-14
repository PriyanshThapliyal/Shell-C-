#pragma once

#include <filesystem>
#include <string>
#include <unistd.h>
#include <iostream>
#include <array>

namespace fs = std::filesystem;

void changeDir(std::string givenPath)
{
    fs::path newPath;

    if(givenPath == ".") return;
    else if(givenPath == "..")
        newPath =   fs::current_path().parent_path();
    else if(givenPath == "~")
        newPath = "/home/squidchampion000";
    else
        newPath = fs::absolute(givenPath);

    if(newPath.empty())
    {
        std::cerr << "cd: No parent directory. \\n";
        return;
    }

    if(chdir(newPath.c_str()) != 0)
    {
        perror("cd");
    }
    return;
}

void pwd()
{
    std::cout << fs::current_path() << std::endl;
}

bool findFile(const std::array<fs::path, 6>& directoryArray, const std::string& filename, fs::path& filePath) {
    for (const auto& dir : directoryArray) {
        fs::path fullPath = dir / filename;
        
        std::error_code ec;
        if (fs::is_regular_file(fullPath, ec)) {
            filePath = fullPath;
            return true;
        }
    }
    return false; 
}

void type(std::string cmd)
{
    const std::array<fs::path, 6> cmdPaths = {
    "/usr/local/bin",
    "/usr/bin",
    "/var/lib/flatpak/exports/bin",
    "/usr/bin/site_perl",
    "/usr/bin/vendor_perl", // Corrected typo from 'vender'
    "/usr/bin/core_perl"
    };
    
    fs::path filePath;

    if(cmd == "cd"|| cmd == "type" || cmd == "pwd")
    {
        std::cout << cmd << " is a builtin." << std::endl;
    }
    else if(findFile(cmdPaths, cmd, filePath))
    {
        std::cout << cmd << " " << filePath << std::endl;
    }
    else
    {
        std::cout << cmd << " is invalid command." << std::endl;
    }
}