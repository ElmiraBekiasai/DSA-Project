#include "Graph.hpp"
#include <iostream>

bool Graph::addNode(int number)
{
    if (findNode(number) != nullptr)
    {
        return false;
    }

    Node *node = new Node(number);
    nodes_.insert(node);
    nodeList_.pushBack(node);

    if (start_ == nullptr)
    {
        start_ = node;
    }
    return true;
}

bool Graph::addEdge(int a, int b, int cost)
{
    Node *first = findNode(a);
    Node *second = findNode(b);

    if (first == nullptr || second == nullptr)
    {
        return false;
    }
    if (a == b || cost < 0)
    {
        return false;
    }
    if (findEdge(first, second) != nullptr)
    {
        return false;
    }

    first->edges.pushBack(Edge{second, cost});
    second->edges.pushBack(Edge{first, cost});
    invalidateDijkstraCache();
    return true;
}

bool Graph::removeEdge(int a, int b)
{
    Node *first = findNode(a);
    Node *second = findNode(b);

    if (first == nullptr || second == nullptr || findEdge(first, second) == nullptr)
    {
        return false;
    }

    first->edges.removeFirstIf([second](const Edge &edge)
                               { return edge.target == second; });
    second->edges.removeFirstIf([first](const Edge &edge)
                                { return edge.target == first; });
    invalidateDijkstraCache();
    return true;
}

bool Graph::updateEdge(int a, int b, int cost)
{
    Node *first = findNode(a);
    Node *second = findNode(b);

    if (first == nullptr || second == nullptr || cost < 0)
    {
        return false;
    }

    Edge *forward = findEdge(first, second);
    Edge *backward = findEdge(second, first);
    if (forward == nullptr || backward == nullptr)
    {
        return false;
    }

    if (forward->cost != cost)
    {
        forward->cost = cost;
        backward->cost = cost;
        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::closeEdge(int a, int b)
{
    return setClosed(a, b, true);
}

bool Graph::openEdge(int a, int b)
{
    return setClosed(a, b, false);
}

bool Graph::setClosed(int a, int b, bool closed)
{
    Node *first = findNode(a);
    Node *second = findNode(b);

    if (first == nullptr || second == nullptr)
    {
        return false;
    }

    Edge *forward = findEdge(first, second);
    Edge *backward = findEdge(second, first);
    if (forward == nullptr || backward == nullptr)
    {
        return false;
    }

    if (forward->closed != closed)
    {
        forward->closed = closed;
        backward->closed = closed;
        invalidateDijkstraCache();
    }
    return true;
}

bool Graph::hasNode(int number) const
{
    return findNode(number) != nullptr;
}

Node *Graph::findNode(int number) const
{
    return nodes_.find(number);
}

const DynamicList<Node *> &Graph::nodes() const
{
    return nodeList_;
}

int Graph::version() const
{
    return graphVersion_;
}

Edge *Graph::findEdge(Node *from, Node *to) const
{
    DynamicList<Edge>::Item *current = from->edges.head();

    while (current != nullptr)
    {
        if (current->value.target == to)
        {
            return &current->value;
        }
        current = current->next;
    }
    return nullptr;
}

void Graph::dfsOrder(DynamicList<int> &order)
{
    order.clear();
    if (start_ == nullptr)
    {
        return;
    }

    dfs(start_, order);

    DynamicList<int>::Item *current = order.head();
    while (current != nullptr)
    {
        findNode(current->value)->visited = false;
        current = current->next;
    }
}

void Graph::printDfsOrder()
{
    DynamicList<int> order;
    dfsOrder(order);

    DynamicList<int>::Item *current = order.head();
    while (current != nullptr)
    {
        std::cout << current->value;
        if (current->next != nullptr)
        {
            std::cout << " ";
        }
        current = current->next;
    }
    std::cout << std::endl;
}

void Graph::printFairMeetingNodes(const DynamicList<int> & /*participants*/)
{
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
}

void Graph::setFairMode()
{
    // TODO
}

bool Graph::setWeightedMode(double /*alpha*/)
{
    // TODO: alpha must be in [0, 1].
    return false;
}

void Graph::invalidateDijkstraCache()
{
    graphVersion_++;
}

void Graph::dfs(Node *node, DynamicList<int> &order)
{
    node->visited = true;
    order.pushBack(node->number);

    DynamicList<Edge>::Item *current = node->edges.head();
    while (current != nullptr)
    {
        Edge &edge = current->value;
        if (!edge.closed && !edge.target->visited)
        {
            dfs(edge.target, order);
        }
        current = current->next;
    }
}