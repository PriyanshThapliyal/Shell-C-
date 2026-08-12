#include <iostream>
#include <vector>
#include <string>
#include <filesystem>

#include "inputParse.hpp"
#include "executeCmd.hpp"

std::string getParhFromHome()
{
    std::string str = std::filesystem::current_path();
    return str;
}

std::vector<std::string> hist;

// TODO: add a history of commands

// std::vector<std::string> history(std::string input)
// {
    // if(input != "")
        // hist.push_back(input);
// }


int main()
{
    while(true)
    {
        std::cout << "[~" << getParhFromHome() << "]$" << std::endl << "->";

        std::string input;
        int leftArgCount;
        std::vector<std::string> parsedArgs;

        std::getline(std::cin, input);

        if(input.find("|") != std::string::npos)
        {
            parsedArgs = pipeParse(input, leftArgCount);
            pipeExecution(parsedArgs, leftArgCount);
        }
        else
        {
            parsedArgs = parser(input);
            executeCommand(parsedArgs);
        }
    }

    return 0;
}