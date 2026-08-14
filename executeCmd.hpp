#pragma once

#include <unistd.h>
#include <sys/wait.h>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdio>

#include "builtin.hpp"

namespace fs = std::filesystem;

std::string executeCommand(std::vector<std::string> input)
{
    if(input.empty()) return " ";

    if(input[0] == "cd")
    {
        if(input.size() == 1) return "Path not provided";
        changeDir(input[1]);
        return "";
    }
    else if(input[0] == "type")
    {
        type(input[1]);
        return "";
    }
    else if(input[0] == "pwd")
    {
        pwd();
        return "";
    }

    pid_t pid = fork();
    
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


void pipeExecution(std::vector<std::string> parsedArgs, int leftArgCount)
{
    if(leftArgCount == 0 || parsedArgs.size() == leftArgCount)
    {
        std::cerr << "Error : Invalid pipe comand format! \n";
        return;
    }

    std::vector<char*> leftCmd, rightCmd;

    for(int i = 0; i < leftArgCount; i++)
    {
        leftCmd.push_back(const_cast<char*>(parsedArgs[i].c_str()));
    }
    leftCmd.push_back(nullptr);

    for(int i = leftArgCount; i < parsedArgs.size(); i++)
    {
        rightCmd.push_back(const_cast<char*>(parsedArgs[i].c_str()));
    }
    rightCmd.push_back(nullptr);


    // Pipe crations
    int pipefd[2];

    if(pipe(pipefd) == -1)
    {
        perror("Pipe failed");
        return;
    }

    pid_t pid1 = fork();

    if(pid1 < 0)
    {
        perror("fork error");
        return;
    }

    if(pid1 == 0)
    {
        close(pipefd[0]);   // Closing the read end of pipe

        dup2(pipefd[1], STDOUT_FILENO);     // Redirecting output to pipe write end
        close(pipefd[1]);   // Closing the write end of pipe

        execvp(leftCmd[0], leftCmd.data());

        perror("execvp left command failed");
        exit(EXIT_FAILURE);
    }

    pid_t pid2 = fork();

    if(pid2 < 0)
    {
        perror("fork error");
        return;
    }

    if(pid2 == 0)
    {
        close(pipefd[1]); // Closing the write end of pipe

        dup2(pipefd[0], STDIN_FILENO);  // Redirecting the input to the pipe read end
        close(pipefd[0]);   // Closing read end

        execvp(rightCmd[0], rightCmd.data());
        
        perror("execvp right command failed");
        exit(EXIT_FAILURE);        
    }

    // Closing pipe
    close(pipefd[0]);
    close(pipefd[1]);

    // Wait for both child process to finish up
    waitpid(pid1, nullptr, 0);
    waitpid(pid2, nullptr, 0);
}

void renApExecute(std::vector<std::string> parsedArgs, int& leftArgCount, std::string opStr)
{
    if(leftArgCount == parsedArgs.size() || leftArgCount == 0)
    {
        std::cerr << "Invalid command" << std::endl;
        return;
    }

    std::string fileName = parsedArgs[leftArgCount];

    std::vector<char*> leftCmd;
    for(int i = 0; i < leftArgCount; i++)
    {
        leftCmd.push_back(const_cast<char*>(parsedArgs[i].c_str()));
    }
    leftCmd.push_back(nullptr);

    int pipefd[2];

    if(pipe(pipefd) == -1)
    {
        perror("pipe failed");
        return;
    }

    pid_t pid = fork();

    if(pid < 0)
    {
        perror("fork error");
        return;
    }

    if(pid == 0)
    {
        close(pipefd[0]);

        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);

        execvp(leftCmd[0], leftCmd.data());

        perror("execvp left command failed");
        exit(EXIT_FAILURE);       
    }

    else
    {
        close(pipefd[1]);

        int mainSTDIN = dup(STDIN_FILENO);

        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        if(opStr == ">>")
        {
            std::ofstream appendFile(fileName, std::ios::app);

            if(appendFile.is_open())
            {
                appendFile << std::cin.rdbuf();
                appendFile.close();
            }
            else
            {
                std::cerr << "error opening file";
            }
        }

        else if(opStr == ">")
        {
            std::ofstream redirectFile(fileName);

            if(redirectFile.is_open())
            {
                redirectFile << std::cin.rdbuf();
                redirectFile.close();
            }
            else
            {
                std::cerr << "error opening file";
            }
        }

        dup2(mainSTDIN, STDIN_FILENO);
        close(mainSTDIN);

        waitpid(pid, nullptr, 0);
    }
    
}