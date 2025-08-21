//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_WEIGHT 50
#define MAX_ITEMS 10

typedef struct {
    int weight;
    int value;
} Item;

typedef struct {
    int total_weight;
    int total_value;
} Solution;

Solution find_optimal_solution(Item items[], int num_items) {
    Solution solution;
    solution.total_weight = 0;
    solution.total_value = 0;

    for (int i = 0; i < num_items; i++) {
        for (int j = MAX_WEIGHT; j >= items[i].weight; j--) {
            solution.total_weight += items[i].weight;
            solution.total_value += items[i].value;
        }
    }

    return solution;
}

void* thread_function(void* args) {
    Solution solution = *(Solution*)args;
    printf("Thread %d: Total weight: %d, Total value: %d\n", pthread_self(), solution.total_weight, solution.total_value);
    return NULL;
}

int main() {
    Item items[MAX_ITEMS] = {{10, 30}, {20, 40}, {30, 50}, {40, 60}, {50, 70}, {60, 80}, {70, 90}, {80, 100}, {90, 110}, {100, 120}};
    int num_items = sizeof(items) / sizeof(items[0]);

    Solution solution = find_optimal_solution(items, num_items);

    pthread_t threads[num_items];
    Solution* solutions = malloc(num_items * sizeof(Solution));

    for (int i = 0; i < num_items; i++) {
        pthread_create(&threads[i], NULL, thread_function, &solutions[i]);
    }

    for (int i = 0; i < num_items; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < num_items; i++) {
        printf("Thread %d: Total weight: %d, Total value: %d\n", i, solutions[i].total_weight, solutions[i].total_value);
    }

    free(solutions);

    return 0;
}