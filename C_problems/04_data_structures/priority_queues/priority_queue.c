/*
 * Priority Queue:
 * Stores value/priority pairs in a max-heap so the highest-priority item is
 * removed first. Supports create, push, pop, and destroy. Use it for task
 * scheduling, Dijkstra's algorithm, event simulation, and urgent-job queues.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
    int priority;
} Item;

typedef struct {
    Item *items;
    size_t size;
    size_t capacity;
} PriorityQueue;

static PriorityQueue pq_create(size_t capacity) {
    PriorityQueue pq = {malloc(capacity * sizeof(*pq.items)), 0, capacity};
    if (capacity == 0 || pq.items == NULL) {
        pq.items = NULL;
        pq.capacity = 0;
    }
    return pq;
}

static void pq_swap(Item *a, Item *b) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}

static int pq_push(PriorityQueue *pq, int value, int priority) {
    if (pq->size == pq->capacity) return 0;
    size_t index = pq->size++;
    pq->items[index] = (Item){value, priority};
    while (index > 0) {
        size_t parent = (index - 1) / 2;
        if (pq->items[parent].priority >= pq->items[index].priority) break;
        pq_swap(&pq->items[parent], &pq->items[index]);
        index = parent;
    }
    return 1;
}

static int pq_pop(PriorityQueue *pq, Item *item) {
    if (pq->size == 0) return 0;
    *item = pq->items[0];
    pq->items[0] = pq->items[--pq->size];
    size_t index = 0;
    while (index * 2 + 1 < pq->size) {
        size_t child = index * 2 + 1;
        if (child + 1 < pq->size &&
            pq->items[child + 1].priority > pq->items[child].priority) child++;
        if (pq->items[index].priority >= pq->items[child].priority) break;
        pq_swap(&pq->items[index], &pq->items[child]);
        index = child;
    }
    return 1;
}

static void pq_destroy(PriorityQueue *pq) {
    free(pq->items);
    pq->items = NULL;
    pq->size = pq->capacity = 0;
}

int main(void) {
    PriorityQueue pq = pq_create(10);
    if (pq.items == NULL) return EXIT_FAILURE;

    pq_push(&pq, 100, 1);
    pq_push(&pq, 200, 3);
    pq_push(&pq, 300, 2);

    Item item;
    while (pq_pop(&pq, &item))
        printf("value=%d priority=%d\n", item.value, item.priority);

    pq_destroy(&pq);
    return EXIT_SUCCESS;
}
