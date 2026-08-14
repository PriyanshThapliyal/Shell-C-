#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <readline/readline.h>
#include <readline/history.h>

#include "inputParse.hpp"
#include "executeCmd.hpp"

std::string getParhFromHome()
{
    std::string str = std::filesystem::current_path();
    return str;
}
 
std::string cmdRead()
{
    char *readlineInput;

        readlineInput = readline("-> ");
        
        std::string cmd(readlineInput);

        if(!cmd.empty())
        {
            add_history(cmd.c_str());
        }

        free(readlineInput);
        return cmd;
}
 
 
int main()
{
    while(true)
    {

        std::string input;
        int leftArgCount;
        std::vector<std::string> parsedArgs;
        
        std::cout << "[~" << getParhFromHome() << "]$" << std::endl;

        // Previous input logic
        // if (!std::getline(std::cin, input)) {
            //If the stream breaks for ANY reason, reset everything!
            // std::cin.clear();   // Clear C++ EOF flag
            // clearerr(stdin);    // Clear C EOF flag
            // std::cout << "\n";
            // continue;
        // }

        input = cmdRead();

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