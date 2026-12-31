#include "BestCafes.hpp"

void dijkstra(Graph &graph, Node *source)
{
    DynamicList<Node *>::Item *current = graph.nodes().head();
    while (current != nullptr)
    {
        current->value->dist = -1;
        current->value->visited = false;
        current = current->next;
    }
    source->dist = 0;
    source->dijkstraResults.clear();

    while (true)
    {
        Node *closest = nullptr;
        current = graph.nodes().head();
        while (current != nullptr)
        {
            Node *node = current->value;
            if (node->visited == false && node->dist != -1)
            {
                if (closest == nullptr || node->dist < closest->dist)
                {
                    closest = node;
                }
            }
            current = current->next;
        }

        if (closest == nullptr)
        {
            break;
        }

        closest->visited = true;
        DijkstraResult found;
        found.destination = closest->number;
        found.distance = closest->dist;
        source->dijkstraResults.pushBack(found);

        DynamicList<Edge>::Item *street = closest->edges.head();
        while (street != nullptr)
        {
            Edge edge = street->value;
            if (edge.closed == false && edge.target->visited == false)
            {
                long long newDistance = closest->dist + edge.cost;
                if (edge.target->dist == -1 || newDistance < edge.target->dist)
                {
                    edge.target->dist = newDistance;
                }
            }
            street = street->next;
        }
    }

    current = graph.nodes().head();
    while (current != nullptr)
    {
        current->value->visited = false;
        current = current->next;
    }
    source->dijkstraCacheVersion = graph.version();
}

long long getDistance(Node *source, int destination)
{
    DynamicList<DijkstraResult>::Item *current = source->dijkstraResults.head();
    while (current != nullptr)
    {
        if (current->value.destination == destination)
        {
            return current->value.distance;
        }
        current = current->next;
    }
    return -1;
}