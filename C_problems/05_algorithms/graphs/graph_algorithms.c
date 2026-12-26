/*
 * Graph Algorithms:
 * Uses an adjacency matrix to demonstrate breadth-first search (BFS),
 * depth-first search (DFS), and Dijkstra's shortest-path algorithm. BFS finds
 * shortest paths in unweighted graphs, DFS explores complete branches, and
 * Dijkstra handles non-negative weighted graphs.
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX

static void bfs(const int *graph, size_t vertices, int start) {
    int *visited = calloc(vertices, sizeof(*visited));
    int *queue = malloc(vertices * sizeof(*queue));
    if (visited == NULL || queue == NULL) {
        free(visited); free(queue); return;
    }
    size_t front = 0, rear = 0;
    queue[rear++] = start;
    visited[start] = 1;
    while (front < rear) {
        int vertex = queue[front++];
        printf("%d ", vertex);
        for (size_t next = 0; next < vertices; next++)
            if (graph[(size_t)vertex * vertices + next] &&
                !visited[next]) {
                visited[next] = 1;
                queue[rear++] = (int)next;
            }
    }
    free(visited); free(queue);
}

static void dfs_visit(const int *graph, size_t vertices, int vertex,
                      int *visited) {
    visited[vertex] = 1;
    printf("%d ", vertex);
    for (size_t next = 0; next < vertices; next++)
        if (graph[(size_t)vertex * vertices + next] && !visited[next])
            dfs_visit(graph, vertices, (int)next, visited);
}

static void dfs(const int *graph, size_t vertices, int start) {
    int *visited = calloc(vertices, sizeof(*visited));
    if (visited == NULL) return;
    dfs_visit(graph, vertices, start, visited);
    free(visited);
}

/* O(V^2): shortest paths from one source with non-negative weights. */
static void dijkstra(const int *graph, size_t vertices, int source) {
    int *distance = malloc(vertices * sizeof(*distance));
    int *used = calloc(vertices, sizeof(*used));
    if (distance == NULL || used == NULL) {
        free(distance); free(used); return;
    }
    for (size_t i = 0; i < vertices; i++) distance[i] = INF;
    distance[source] = 0;
    for (size_t step = 0; step < vertices; step++) {
        int current = -1;
        for (size_t i = 0; i < vertices; i++)
            if (!used[i] && (current == -1 || distance[i] < distance[current]))
                current = (int)i;
        if (current == -1 || distance[current] == INF) break;
        used[current] = 1;
        for (size_t next = 0; next < vertices; next++) {
            int weight = graph[(size_t)current * vertices + next];
            if (weight > 0 && distance[current] != INF &&
                distance[current] + weight < distance[next])
                distance[next] = distance[current] + weight;
        }
    }
    for (size_t i = 0; i < vertices; i++)
        printf("%zu:%d ", i, distance[i] == INF ? -1 : distance[i]);
    free(distance); free(used);
}

int main(void) {
    int graph[] = {
        0, 1, 1, 0, 0,
        1, 0, 0, 1, 0,
        1, 0, 0, 0, 1,
        0, 1, 0, 0, 0,
        0, 0, 1, 0, 0
    };
    printf("BFS: "); bfs(graph, 5, 0); putchar('\n');
    printf("DFS: "); dfs(graph, 5, 0); putchar('\n');

    int weighted[] = {
        0, 7, 9, 0, 14,
        7, 0, 10, 15, 0,
        9, 10, 0, 11, 2,
        0, 15, 11, 0, 6,
        14, 0, 2, 6, 0
    };
    printf("Dijkstra: "); dijkstra(weighted, 5, 0); putchar('\n');
    return EXIT_SUCCESS;
}
