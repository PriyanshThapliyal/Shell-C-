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

        std::string input;
        int leftArgCount;
        std::vector<std::string> parsedArgs;
        
        std::cout << "[~" << getParhFromHome() << "]$" << std::endl << "->";

        if (!std::getline(std::cin, input)) {
        // If the stream breaks for ANY reason, reset everything!
        std::cin.clear();   // Clear C++ EOF flag
        clearerr(stdin);    // Clear C EOF flag
        std::cout << "\n";
        continue;
    }

        if(input == "exit") return 0;

        if(input.find("|") != std::string::npos)
        {
            parsedArgs = pipeParse(input, leftArgCount);
            pipeExecution(parsedArgs, leftArgCount);
        }
        else if(input.find(">>")  != std::string::npos || input.find(">") != std::string::npos)
        {
            parsedArgs = renApParse(input, leftArgCount);
            if(input.find("<<"))
                renApExecute(parsedArgs, leftArgCount, ">>");
            else
                renApExecute(parsedArgs, leftArgCount, ">");
        }
        else
        {
            parsedArgs = parser(input);
            executeCommand(parsedArgs);
        }
    }

    return 0;
}