#include <iostream>
#include <vector>
#include <string>
#include <filesystem>

#include "inputParse.hpp"
#include "executeCmd.hpp"

std::string getParhFromHome()
{
    std::string str = std::filesystem::current_path();
    return str.substr(str.find_last_of("/") + 1);
}

int main()
{
    while(true)
    {
        std::cout << "[~" << getParhFromHome() << "]$";

        std::string input;
        std::getline(std::cin, input);

        std::vector<std::string> parsedInput = parser(input);

        std::cout << executeCommand(parsedInput) << std::endl;
    }

    return 0;
}