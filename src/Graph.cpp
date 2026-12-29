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
    return true;
}

bool Graph::updateEdge(int /*a*/, int /*b*/, int /*cost*/)
{
    // TODO: keep open/closed state; invalidate cache on real change.
    return false;
}

bool Graph::closeEdge(int /*a*/, int /*b*/)
{
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::openEdge(int /*a*/, int /*b*/)
{
    // TODO: keep cost; invalidate cache on real change.
    return false;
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

void Graph::printDfsOrder()
{
    // TODO: space-separated, one line; open edges only; independent runs.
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
    // TODO: bump graphVersion_; stale caches are detected lazily.
}

void Graph::dfs(Node * /*node*/)
{
    // TODO: skip closed edges; reset visited afterwards.
}