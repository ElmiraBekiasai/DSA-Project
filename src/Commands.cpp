#include "Commands.hpp"
#include <sstream>

void bestCafes(Graph &graph, const DynamicList<int> &members, double alpha, DynamicList<int> &result);

bool Commands::loadMap(std::istream &input, std::string &error)
{
    if (!graph_.nodes().isEmpty())
    {
        error = "map is already loaded";
        return false;
    }

    int nodeCount = 0, edgeCount = 0;
    if (!readInt(input, nodeCount) || !readInt(input, edgeCount) || nodeCount < 0 || edgeCount < 0)
    {
        error = "invalid node or edge count";
        return false;
    }

    for (int i = 0; i < nodeCount; i++)
    {
        int number = 0;
        if (!readInt(input, number) || !graph_.addNode(number))
        {
            error = "invalid cafe number";
            return false;
        }
    }

    for (int i = 0; i < edgeCount; i++)
    {
        int a = 0, b = 0, cost = 0;
        if (!readInt(input, a) || !readInt(input, b) || !readInt(input, cost) || !graph_.addEdge(a, b, cost))
        {
            error = "invalid street";
            return false;
        }
    }

    std::string rest;
    std::getline(input, rest);
    if (rest.find_first_not_of(" \t\r") != std::string::npos)
    {
        error = "extra data after map";
        return false;
    }
    return true;
}

void Commands::nodeIds(DynamicList<int> &ids) const
{
    ids.clear();
    DynamicList<Node *>::Item *current = graph_.nodes().head();

    while (current != nullptr)
    {
        ids.pushBack(current->value->number);
        current = current->next;
    }
}

void Commands::edges(DynamicList<Street> &streets) const
{
    streets.clear();
    DynamicList<Node *>::Item *current = graph_.nodes().head();

    while (current != nullptr)
    {
        Node *node = current->value;
        DynamicList<Edge>::Item *item = node->edges.head();

        while (item != nullptr)
        {
            Edge edge = item->value;
            if (node->number < edge.target->number)
            {
                streets.pushBack(Street{node->number, edge.target->number, edge.cost, edge.closed});
            }
            item = item->next;
        }
        current = current->next;
    }
}

bool Commands::readInt(std::istream &input, int &value) const
{
    std::string word;
    if (!(input >> word))
    {
        return false;
    }
    return toInt(word, value);
}

CommandResult Commands::execute(const std::string &line)
{
    CommandResult result;
    std::stringstream input(line);
    std::string command, first, second, third, extra;
    input >> command >> first >> second >> third >> extra;

    int count = 0;
    if (first != "")
        count = 1;
    if (second != "")
        count = 2;
    if (third != "")
        count = 3;
    if (extra != "")
        count = 4;

    if (command == "")
    {
        return result;
    }

    if (command == "exit" && count == 0)
    {
        result.exit = true;
    }
    else if (command == "test" && count == 0)
    {
        DynamicList<int> order;
        graph_.dfsOrder(order);
        result.hasOutput = true;
        result.output = listToText(order);
    }
    else if (command == "join" && count == 1)
    {
        joinCommand(first, result);
    }
    else if (command == "left" && count == 1)
    {
        leftCommand(first, result);
    }
    else if (command == "mode" && (count == 1 || count == 2))
    {
        modeCommand(first, second, result);
    }
    else if ((command == "add" || command == "update") && count == 3)
    {
        addOrUpdate(command, first, second, third, result);
    }
    else if ((command == "remove" || command == "close" || command == "open") && count == 2)
    {
        changeStreet(command, first, second, result);
    }
    else
    {
        result.error = "invalid command";
    }

    return result;
}

Graph &Commands::graph()
{
    return graph_;
}

const DynamicList<int> &Commands::members() const
{
    return members_;
}

void Commands::joinCommand(const std::string &node, CommandResult &result)
{
    int number = 0;
    if (!toInt(node, number) || !graph_.hasNode(number))
    {
        result.error = "invalid cafe number";
        return;
    }

    members_.pushBack(number);
    addResult(result);
}

void Commands::leftCommand(const std::string &node, CommandResult &result)
{
    int number = 0;
    if (!toInt(node, number))
    {
        result.error = "invalid cafe number";
        return;
    }

    bool removed = members_.removeFirstIf([number](int member)
                                          { return member == number; });

    if (!removed)
    {
        result.error = "no member at this cafe";
        return;
    }
    addResult(result);
}

void Commands::modeCommand(const std::string &name, const std::string &value, CommandResult &result)
{
    if (name == "fair" && value == "")
    {
        alpha_ = 1.0;
    }
    else if (name == "weighted" && value != "")
    {
        double alpha = 0;
        if (!toDouble(value, alpha) || alpha < 0 || alpha > 1)
        {
            result.error = "alpha must be between 0 and 1";
            return;
        }
        alpha_ = alpha;
    }
    else
    {
        result.error = "invalid mode";
        return;
    }

    if (!members_.isEmpty())
    {
        addResult(result);
    }
}

void Commands::addOrUpdate(const std::string &command, const std::string &u, const std::string &v,
                           const std::string &w, CommandResult &result)
{
    int a = 0, b = 0, cost = 0;
    if (!toInt(u, a) || !toInt(v, b) || !toInt(w, cost))
    {
        result.error = "invalid number";
        return;
    }

    bool done = false;
    if (command == "add")
    {
        done = graph_.addEdge(a, b, cost);
    }
    else
    {
        done = graph_.updateEdge(a, b, cost);
    }

    if (!done)
    {
        result.error = "invalid street";
        return;
    }
    if (!members_.isEmpty())
    {
        addResult(result);
    }
}

void Commands::changeStreet(const std::string &command, const std::string &u, const std::string &v,
                            CommandResult &result)
{
    int a = 0, b = 0;
    if (!toInt(u, a) || !toInt(v, b))
    {
        result.error = "invalid number";
        return;
    }

    bool done = false;
    if (command == "remove")
    {
        done = graph_.removeEdge(a, b);
    }
    else if (command == "close")
    {
        done = graph_.closeEdge(a, b);
    }
    else
    {
        done = graph_.openEdge(a, b);
    }

    if (!done)
    {
        result.error = "invalid street";
        return;
    }
    if (!members_.isEmpty())
    {
        addResult(result);
    }
}

void Commands::addResult(CommandResult &result)
{
    DynamicList<int> cafes;
    bestCafes(graph_, members_, alpha_, cafes);

    result.hasOutput = true;
    if (cafes.isEmpty())
    {
        result.output = "None";
    }
    else
    {
        result.output = listToText(cafes);
    }
}

std::string Commands::listToText(const DynamicList<int> &list) const
{
    std::string text = "";
    DynamicList<int>::Item *current = list.head();

    while (current != nullptr)
    {
        if (text != "")
        {
            text += " ";
        }
        text += std::to_string(current->value);
        current = current->next;
    }
    return text;
}

bool Commands::toInt(const std::string &text, int &value) const
{
    std::stringstream input(text);
    char left;
    if (!(input >> value))
    {
        return false;
    }
    return !(input >> left);
}

bool Commands::toDouble(const std::string &text, double &value) const
{
    std::stringstream input(text);
    char left;
    if (!(input >> value))
    {
        return false;
    }
    return !(input >> left);
}