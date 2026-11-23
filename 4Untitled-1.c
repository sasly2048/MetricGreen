// Bellman-Ford (C)
#include <stdio.h>
#include <limits.h>

struct Edge {
    int src, dest, weight;
};

void BellmanFord(struct Edge e[], int V, int E, int src) {
    int dist[V];

    for (int i = 0; i < V; i++)
        dist[i] = INT_MAX;
    dist[src] = 0;

    for (int i = 1; i <= V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = e[j].src, v = e[j].dest, w = e[j].weight;
            if (dist[u] != INT_MAX && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
        }
    }
    for (int j = 0; j < E; j++) {
        int u = e[j].src, v = e[j].dest, w = e[j].weight;
        if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
            printf("Negative weight cycle detected\n");
            return;
        }
    }
    printf("Vertex\tDistance\n");
    for (int i = 0; i < V; i++) {
        printf("%d\t", i);
        if (dist[i] == INT_MAX)
            printf("INF\n");
        else
            printf("%d\n", dist[i]);
    }
}

int main() {
    int V = 5, E = 8;
    struct Edge e[] = {
        {0, 1, -1}, {0, 2, 4}, {1, 2, 3}, {1, 3, 2},
        {1, 4, 2},  {3, 2, 5}, {3, 1, 1}, {4, 3, -3}
    };
    BellmanFord(e, V, E, 0);
    return 0;
}
Algorithm:
1. Input: graph with V vertices, E edges (u, v, w), and source src.
2. Initialize dist[i] = ∞ for all vertices; set dist[src] = 0.
3. Repeat V-1 times (a shortest path has at most V-1 edges):
4. For each edge (u, v, w): if dist[u] ≠ ∞ and dist[u] + w < dist[v], set dist[v] = dist[u] + w
(relax).
5. Do one more pass over all edges: if any edge can still be relaxed, a negative-weight
cycle exists — report it and stop.
6. Otherwise print dist[] (∞ = unreachable).
