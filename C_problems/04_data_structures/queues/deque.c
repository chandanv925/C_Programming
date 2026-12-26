/*
 * Double-Ended Queue (Deque):
 * A circular-array container that allows insertion and removal at either end.
 * Supports push/pop from the front and back. Use it for sliding-window
 * problems, palindrome checks, and algorithms that need FIFO and LIFO access.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *items;
    size_t capacity;
    size_t front;
    size_t size;
} Deque;

static Deque deque_create(size_t capacity) {
    Deque deque = {malloc(capacity * sizeof(*deque.items)), capacity, 0, 0};
    if (capacity == 0 || deque.items == NULL) {
        deque.items = NULL;
        deque.capacity = 0;
    }
    return deque;
}

static int deque_push_front(Deque *deque, int value) {
    if (deque->size == deque->capacity) return 0;
    deque->front = (deque->front + deque->capacity - 1) % deque->capacity;
    deque->items[deque->front] = value;
    deque->size++;
    return 1;
}

static int deque_push_back(Deque *deque, int value) {
    if (deque->size == deque->capacity) return 0;
    size_t rear = (deque->front + deque->size) % deque->capacity;
    deque->items[rear] = value;
    deque->size++;
    return 1;
}

static int deque_pop_front(Deque *deque, int *value) {
    if (deque->size == 0) return 0;
    *value = deque->items[deque->front];
    deque->front = (deque->front + 1) % deque->capacity;
    deque->size--;
    return 1;
}

static int deque_pop_back(Deque *deque, int *value) {
    if (deque->size == 0) return 0;
    size_t rear = (deque->front + deque->size - 1) % deque->capacity;
    *value = deque->items[rear];
    deque->size--;
    return 1;
}

static void deque_destroy(Deque *deque) {
    free(deque->items);
    deque->items = NULL;
    deque->capacity = deque->front = deque->size = 0;
}

int main(void) {
    Deque deque = deque_create(5);
    if (deque.items == NULL) return EXIT_FAILURE;

    deque_push_back(&deque, 20);
    deque_push_back(&deque, 30);
    deque_push_front(&deque, 10);

    int value;
    while (deque_pop_front(&deque, &value)) printf("%d ", value);
    putchar('\n');

    deque_destroy(&deque);
    return EXIT_SUCCESS;
}
