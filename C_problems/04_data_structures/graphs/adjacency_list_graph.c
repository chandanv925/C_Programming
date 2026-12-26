/*
 * Graph with Adjacency Lists:
 * Represents vertices as array positions and outgoing edges as linked lists.
 * Supports edge insertion/removal, edge lookup, breadth-first traversal, and
 * destruction. Use adjacency lists for sparse graphs such as networks, maps,
 * dependency graphs, and social connections.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Edge {
    int destination;
    struct Edge *next;
} Edge;

typedef struct {
    Edge **adjacency;
    size_t vertex_count;
} Graph;

static Graph graph_create(size_t vertex_count) {
    Graph graph = {calloc(vertex_count, sizeof(*graph.adjacency)), vertex_count};
    if (vertex_count == 0 || graph.adjacency == NULL) {
        graph.adjacency = NULL;
        graph.vertex_count = 0;
    }
    return graph;
}

static int graph_add_edge(Graph *graph, int source, int destination) {
    if (source < 0 || destination < 0 ||
        (size_t)source >= graph->vertex_count ||
        (size_t)destination >= graph->vertex_count) return 0;

    Edge *edge = malloc(sizeof(*edge));
    if (edge == NULL) return 0;
    edge->destination = destination;
    edge->next = graph->adjacency[source];
    graph->adjacency[source] = edge;
    return 1;
}

static int graph_has_edge(const Graph *graph, int source, int destination) {
    if (source < 0 || destination < 0 ||
        (size_t)source >= graph->vertex_count ||
        (size_t)destination >= graph->vertex_count) return 0;
    for (Edge *edge = graph->adjacency[source]; edge != NULL; edge = edge->next)
        if (edge->destination == destination) return 1;
    return 0;
}

static int graph_remove_edge(Graph *graph, int source, int destination) {
    if (source < 0 || destination < 0 ||
        (size_t)source >= graph->vertex_count ||
        (size_t)destination >= graph->vertex_count) return 0;
    Edge **link = &graph->adjacency[source];
    while (*link != NULL) {
        Edge *edge = *link;
        if (edge->destination == destination) {
            *link = edge->next;
            free(edge);
            return 1;
        }
        link = &edge->next;
    }
    return 0;
}

static void graph_bfs(const Graph *graph, int start) {
    if (start < 0 || (size_t)start >= graph->vertex_count) return;
    int *visited = calloc(graph->vertex_count, sizeof(*visited));
    int *queue = malloc(graph->vertex_count * sizeof(*queue));
    if (visited == NULL || queue == NULL) {
        free(visited);
        free(queue);
        return;
    }

    size_t front = 0, rear = 0;
    queue[rear++] = start;
    visited[start] = 1;
    while (front < rear) {
        int vertex = queue[front++];
        printf("%d ", vertex);
        for (Edge *edge = graph->adjacency[vertex]; edge != NULL; edge = edge->next) {
            if (!visited[edge->destination]) {
                visited[edge->destination] = 1;
                queue[rear++] = edge->destination;
            }
        }
    }
    free(visited);
    free(queue);
}

static void graph_destroy(Graph *graph) {
    for (size_t i = 0; i < graph->vertex_count; i++) {
        Edge *edge = graph->adjacency[i];
        while (edge != NULL) {
            Edge *next = edge->next;
            free(edge);
            edge = next;
        }
    }
    free(graph->adjacency);
    graph->adjacency = NULL;
    graph->vertex_count = 0;
}

int main(void) {
    Graph graph = graph_create(5);
    if (graph.adjacency == NULL) return EXIT_FAILURE;

    graph_add_edge(&graph, 0, 1);
    graph_add_edge(&graph, 0, 2);
    graph_add_edge(&graph, 1, 3);
    graph_add_edge(&graph, 2, 4);

    graph_bfs(&graph, 0);
    putchar('\n');
    printf("0->2: %s\n", graph_has_edge(&graph, 0, 2) ? "yes" : "no");
    graph_remove_edge(&graph, 0, 2);
    printf("0->2 after removal: %s\n",
           graph_has_edge(&graph, 0, 2) ? "yes" : "no");

    graph_destroy(&graph);
    return EXIT_SUCCESS;
}
