/*
 * Binary Min-Heap:
 * A complete binary tree stored in an array, with the smallest value at the
 * root. Supports insert and extract-min while maintaining heap order. Use it
 * for priority scheduling, heap sort, and finding the smallest item repeatedly.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *items;
    size_t size;
    size_t capacity;
} MinHeap;

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static MinHeap heap_create(size_t capacity) {
    MinHeap heap = {malloc(capacity * sizeof(*heap.items)), 0, capacity};
    if (capacity == 0 || heap.items == NULL) {
        heap.items = NULL;
        heap.capacity = 0;
    }
    return heap;
}

static int heap_push(MinHeap *heap, int value) {
    if (heap->size == heap->capacity) return 0;
    size_t index = heap->size++;
    heap->items[index] = value;
    while (index > 0) {
        size_t parent = (index - 1) / 2;
        if (heap->items[parent] <= heap->items[index]) break;
        swap(&heap->items[parent], &heap->items[index]);
        index = parent;
    }
    return 1;
}

static int heap_pop(MinHeap *heap, int *value) {
    if (heap->size == 0) return 0;
    *value = heap->items[0];
    heap->items[0] = heap->items[--heap->size];
    size_t index = 0;
    while (index * 2 + 1 < heap->size) {
        size_t child = index * 2 + 1;
        if (child + 1 < heap->size &&
            heap->items[child + 1] < heap->items[child]) child++;
        if (heap->items[index] <= heap->items[child]) break;
        swap(&heap->items[index], &heap->items[child]);
        index = child;
    }
    return 1;
}

static void heap_destroy(MinHeap *heap) {
    free(heap->items);
    heap->items = NULL;
    heap->size = heap->capacity = 0;
}

int main(void) {
    MinHeap heap = heap_create(10);
    if (heap.items == NULL) return EXIT_FAILURE;

    int values[] = {7, 3, 9, 1, 5};
    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++)
        heap_push(&heap, values[i]);

    int value;
    while (heap_pop(&heap, &value)) printf("%d ", value);
    putchar('\n');

    heap_destroy(&heap);
    return EXIT_SUCCESS;
}
