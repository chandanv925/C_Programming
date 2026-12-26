/*
 * Disjoint Set (Union-Find):
 * Tracks which elements belong to the same group. Supports find with path
 * compression and union by rank. Use it for connected components, cycle
 * detection in graphs, Kruskal's algorithm, and grouping dynamic connections.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *parent;
    int *rank;
    size_t size;
} DisjointSet;

static DisjointSet ds_create(size_t size) {
    DisjointSet set = {malloc(size * sizeof(*set.parent)),
                       malloc(size * sizeof(*set.rank)), size};
    if (size == 0 || set.parent == NULL || set.rank == NULL) {
        free(set.parent);
        free(set.rank);
        set.parent = NULL;
        set.rank = NULL;
        set.size = 0;
        return set;
    }
    for (size_t i = 0; i < size; i++) {
        set.parent[i] = (int)i;
        set.rank[i] = 0;
    }
    return set;
}

static int ds_find(DisjointSet *set, int item) {
    if (item < 0 || (size_t)item >= set->size) return -1;
    if (set->parent[item] != item)
        set->parent[item] = ds_find(set, set->parent[item]);
    return set->parent[item];
}

static int ds_union(DisjointSet *set, int a, int b) {
    int root_a = ds_find(set, a);
    int root_b = ds_find(set, b);
    if (root_a < 0 || root_b < 0 || root_a == root_b) return 0;
    if (set->rank[root_a] < set->rank[root_b]) {
        set->parent[root_a] = root_b;
    } else {
        set->parent[root_b] = root_a;
        if (set->rank[root_a] == set->rank[root_b]) set->rank[root_a]++;
    }
    return 1;
}

static void ds_destroy(DisjointSet *set) {
    free(set->parent);
    free(set->rank);
    set->parent = NULL;
    set->rank = NULL;
    set->size = 0;
}

int main(void) {
    DisjointSet set = ds_create(6);
    if (set.parent == NULL) return EXIT_FAILURE;

    ds_union(&set, 0, 1);
    ds_union(&set, 1, 2);
    ds_union(&set, 3, 4);

    printf("0 and 2 connected: %s\n",
           ds_find(&set, 0) == ds_find(&set, 2) ? "yes" : "no");
    printf("0 and 4 connected: %s\n",
           ds_find(&set, 0) == ds_find(&set, 4) ? "yes" : "no");

    ds_destroy(&set);
    return EXIT_SUCCESS;
}
