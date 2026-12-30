#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "HashTable.hpp"

class Graph
{
public:
    bool addNode(int number);
    bool addEdge(int a, int b, int cost);
    bool removeEdge(int a, int b);
    bool updateEdge(int a, int b, int cost);
    bool closeEdge(int a, int b);
    bool openEdge(int a, int b);

    bool hasNode(int number) const;
    Node *findNode(int number) const;
    const DynamicList<Node *> &nodes() const;
    int version() const;

    void dfsOrder(DynamicList<int> &order);
    void printDfsOrder();
    void printFairMeetingNodes(const DynamicList<int> &participants);

    void setFairMode();
    bool setWeightedMode(double alpha);

private:
    HashTable nodes_;
    DynamicList<Node *> nodeList_;
    Node *start_ = nullptr;

    double alpha_ = 1.0; // 1.0 = fair mode
    int graphVersion_ = 0;

    static constexpr double kScoreTolerance = 1e-9;

    Edge *findEdge(Node *from, Node *to) const;
    void dfs(Node *node, DynamicList<int> &order);
    void invalidateDijkstraCache();
    bool setClosed(int a, int b, bool closed);

    // TODO: private helpers (visited reset, distance computation).
};

#endif