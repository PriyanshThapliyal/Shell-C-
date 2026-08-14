#pragma once

#include <string>
#include <vector>
#include <sstream>

std::vector<std::string> parser(std::string s)
{
    std::stringstream ss(s);
    std::vector<std::string> inputParsed;

    std::string word;

    while(ss >> word)
    {
        inputParsed.push_back(word);
    }

    return inputParsed;
}

std::vector<std::string> pipeParse(std::string s, int &arg1)
{
    std::stringstream ss(s);
    std::vector<std::string> inputParsed;

    std::string word;

    while(ss >> word)
    {
        if(word == "|") {break;}
        inputParsed.push_back(word);
    }

    arg1 = inputParsed.size();

    while(ss >> word)
    {
        inputParsed.push_back(word);
    }

    return inputParsed;
}

std::vector<std::string> renApParse(std::string s, int &arg1)
{
    std::stringstream ss(s);
    std::vector<std::string> inputParsed;

    std::string word;

    while(ss >> word)
    {
        if(word == ">" || word == ">>") {break;}
        inputParsed.push_back(word);
    }

    arg1 = inputParsed.size();

    while(ss >> word)
    {
        inputParsed.push_back(word);
    }

    return inputParsed;
}