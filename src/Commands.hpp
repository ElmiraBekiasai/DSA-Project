#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include <string>
#include "Graph.hpp"

struct CommandResult
{
    bool hasOutput = false;
    std::string output;
    std::string error;
    bool exit = false;
};

class Commands
{
public:
    CommandResult execute(const std::string &line);
    Graph &graph();
    const DynamicList<int> &members() const;

private:
    Graph graph_;
    DynamicList<int> members_;
    double alpha_ = 1.0;

    void joinCommand(const std::string &node, CommandResult &result);
    void leftCommand(const std::string &node, CommandResult &result);
    void modeCommand(const std::string &name, const std::string &value, CommandResult &result);
    void addOrUpdate(const std::string &command, const std::string &u, const std::string &v,
                     const std::string &w, CommandResult &result);
    void changeStreet(const std::string &command, const std::string &u, const std::string &v,
                      CommandResult &result);
    void addResult(CommandResult &result);
    std::string listToText(const DynamicList<int> &list) const;
    bool toInt(const std::string &text, int &value) const;
    bool toDouble(const std::string &text, double &value) const;
};

#endif