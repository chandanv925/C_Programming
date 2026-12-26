/*
 * Greedy Algorithms:
 * Builds a solution by choosing the locally best option at each step.
 * Demonstrates activity selection and fractional knapsack. Greedy methods are
 * appropriate when a local choice can be proven to lead to a global optimum.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start;
    int finish;
} Activity;

typedef struct {
    int weight;
    int value;
} Item;

static void swap_activities(Activity *a, Activity *b) {
    Activity temp = *a; *a = *b; *b = temp;
}

/* O(n log n) after sorting: maximum compatible activities. */
int activity_selection(Activity *activities, size_t count) {
    for (size_t i = 0; i + 1 < count; i++) {
        size_t minimum = i;
        for (size_t j = i + 1; j < count; j++)
            if (activities[j].finish < activities[minimum].finish) minimum = j;
        if (minimum != i) swap_activities(&activities[i], &activities[minimum]);
    }
    int selected = 0, finish_time = 0;
    for (size_t i = 0; i < count; i++)
        if (activities[i].start >= finish_time) {
            selected++;
            finish_time = activities[i].finish;
        }
    return selected;
}

/* O(n log n): fractional knapsack maximum value. */
double fractional_knapsack(Item *items, size_t count, int capacity) {
    for (size_t i = 0; i + 1 < count; i++) {
        size_t best = i;
        for (size_t j = i + 1; j < count; j++)
            if ((double)items[j].value / items[j].weight >
                (double)items[best].value / items[best].weight) best = j;
        if (best != i) {
            Item temp = items[i]; items[i] = items[best]; items[best] = temp;
        }
    }
    double value = 0.0;
    for (size_t i = 0; i < count && capacity > 0; i++) {
        int used = items[i].weight < capacity ? items[i].weight : capacity;
        value += (double)used * items[i].value / items[i].weight;
        capacity -= used;
    }
    return value;
}

int main(void) {
    Activity activities[] = {{1,3},{2,5},{4,7},{6,9},{8,10}};
    printf("activities=%d\n",
           activity_selection(activities, sizeof(activities) / sizeof(activities[0])));
    Item items[] = {{10,60},{20,100},{30,120}};
    printf("fractional value=%.2f\n",
           fractional_knapsack(items, 3, 50));
    return EXIT_SUCCESS;
}
