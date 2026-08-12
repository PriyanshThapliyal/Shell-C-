#pragma once

#include <unistd.h>
#include <sys/wait.h>
#include <iostream>
#include <vector>
#include <string>

#include "cd.hpp"

std::string executeCommand(std::vector<std::string> input)
{
    if(input.empty()) return " ";

    pid_t pid = fork();

    if(input[0] == "cd")
    {
        if(input.size() == 1) return "Path not provided";
        changeDir(input[1]);
        return "";
    }
    
    if(pid == 0)
    {
        // converting std::vector array to char* for execvp
        char* args[input.size() + 1];
        for(size_t i = 0; i < input.size(); i++)
        {
            args[i] = const_cast<char*>(input[i].c_str());
        }

        args[input.size()] = NULL;

        execvp(args[0], args);

        perror("execvp failed");
        exit(1);
    }

    else if(pid > 0)
    {
        int status;
        waitpid(pid, &status, 0);
    }

    else{
        perror("Fork failed!");
    }
    return "";
}