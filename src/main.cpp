#include <iostream>
#include <string>

#include "Commands.hpp"

// Input:
//   <node count> <edge count>
//   <node numbers>
//   <u> <v> <cost>        (one line per street)
//
// Commands: test | join <node> | left <node> |
//           update <u> <v> <cost> | close <u> <v> | open <u> <v> |
//           add <u> <v> <cost> | remove <u> <v> |
//           mode fair | mode weighted <a> | exit
//
// Do not print prompt characters.

static bool loadMap(std::istream &input, Graph &graph)
{
    int nodeCount = 0;
    int edgeCount = 0;
    if (!(input >> nodeCount >> edgeCount) || nodeCount < 0 || edgeCount < 0)
    {
        return false;
    }

    for (int i = 0; i < nodeCount; ++i)
    {
        int number = 0;
        if (!(input >> number) || !graph.addNode(number))
        {
            return false;
        }
    }
    for (int i = 0; i < edgeCount; ++i)
    {
        int a = 0, b = 0, cost = 0;
        if (!(input >> a >> b >> cost) || !graph.addEdge(a, b, cost))
        {
            return false;
        }
    }

    std::string rest;
    std::getline(input, rest);
    return rest.find_first_not_of(" \t\r") == std::string::npos;
}

int main()
{
    Commands commands;
    if (!loadMap(std::cin, commands.graph()))
    {
        std::cerr << "invalid map input" << std::endl;
        return 1;
    }

    std::string line;
    while (std::getline(std::cin, line))
    {
        CommandResult result = commands.execute(line);
        if (result.exit)
        {
            break;
        }
        if (!result.error.empty())
        {
            std::cerr << result.error << std::endl;
        }
        if (result.hasOutput)
        {
            std::cout << result.output << std::endl;
        }
    }
    return 0;
}