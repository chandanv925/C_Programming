/*
 * Array Stack:
 * A last-in-first-out (LIFO) container backed by a dynamic array. The top
 * index identifies the next insertion position. Supports push, pop, peek,
 * creation, and destruction. Use stacks for expression evaluation, undo
 * operations, function-call simulation, and depth-first traversal.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *items;
    size_t capacity;
    size_t top;
} Stack;

static Stack stack_create(size_t capacity) {
    Stack stack = {malloc(capacity * sizeof(*stack.items)), capacity, 0};
    if (capacity == 0 || stack.items == NULL) {
        stack.items = NULL;
        stack.capacity = 0;
    }
    return stack;
}

static int stack_push(Stack *stack, int value) {
    if (stack->top == stack->capacity) return 0;
    stack->items[stack->top++] = value;
    return 1;
}

static int stack_pop(Stack *stack, int *value) {
    if (stack->top == 0) return 0;
    *value = stack->items[--stack->top];
    return 1;
}

static int stack_peek(const Stack *stack, int *value) {
    if (stack->top == 0) return 0;
    *value = stack->items[stack->top - 1];
    return 1;
}

static void stack_destroy(Stack *stack) {
    free(stack->items);
    stack->items = NULL;
    stack->capacity = stack->top = 0;
}

int main(void) {
    Stack stack = stack_create(4);
    if (stack.items == NULL) return EXIT_FAILURE;

    stack_push(&stack, 10);
    stack_push(&stack, 20);
    stack_push(&stack, 30);

    int value;
    while (stack_pop(&stack, &value)) printf("%d ", value);
    putchar('\n');

    stack_destroy(&stack);
    return EXIT_SUCCESS;
}
