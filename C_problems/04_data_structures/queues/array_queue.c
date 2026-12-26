/*
 * Circular Array Queue:
 * A first-in-first-out (FIFO) container that reuses empty array positions by
 * wrapping the front index. Supports enqueue, dequeue, front lookup, creation,
 * and destruction. Use it for task scheduling, buffering, and breadth-first
 * traversal.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *items;
    size_t capacity;
    size_t front;
    size_t size;
} Queue;

static Queue queue_create(size_t capacity) {
    Queue queue = {malloc(capacity * sizeof(*queue.items)), capacity, 0, 0};
    if (capacity == 0 || queue.items == NULL) {
        queue.items = NULL;
        queue.capacity = 0;
    }
    return queue;
}

static int queue_enqueue(Queue *queue, int value) {
    if (queue->size == queue->capacity) return 0;
    size_t rear = (queue->front + queue->size) % queue->capacity;
    queue->items[rear] = value;
    queue->size++;
    return 1;
}

static int queue_dequeue(Queue *queue, int *value) {
    if (queue->size == 0) return 0;
    *value = queue->items[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return 1;
}

static int queue_front(const Queue *queue, int *value) {
    if (queue->size == 0) return 0;
    *value = queue->items[queue->front];
    return 1;
}

static void queue_destroy(Queue *queue) {
    free(queue->items);
    queue->items = NULL;
    queue->capacity = queue->front = queue->size = 0;
}

int main(void) {
    Queue queue = queue_create(4);
    if (queue.items == NULL) return EXIT_FAILURE;

    queue_enqueue(&queue, 10);
    queue_enqueue(&queue, 20);
    queue_enqueue(&queue, 30);

    int value;
    while (queue_dequeue(&queue, &value)) printf("%d ", value);
    putchar('\n');

    queue_destroy(&queue);
    return EXIT_SUCCESS;
}
