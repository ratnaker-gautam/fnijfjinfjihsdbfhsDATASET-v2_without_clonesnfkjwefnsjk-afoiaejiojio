//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    // Define a macro to generate a random number between 0 and 9
#define rand_num() (rand() % 10)

    // Create a linked list of 10,000 nodes
struct node {
    int data;
    struct node* next;
};
struct node* create_list(int n) {
    struct node* head = malloc(sizeof(struct node));
    head->data = rand_num();
    struct node* tail = head;
    for (int i = 1; i < n; i++) {
        tail->next = malloc(sizeof(struct node));
        tail = tail->next;
        tail->data = rand_num();
    }
    return head;
}

    // Benchmark the insertion sort algorithm
void insertion_sort(struct node* head) {
    struct node* current = head;
    struct node* i = NULL;
    while (current) {
        i = current->next;
        while (i) {
            if (current->data > i->data) {
                int temp = current->data;
                current->data = i->data;
                i->data = temp;
            }
            i = i->next;
        }
        current = current->next;
    }
}

    // Measure the time taken for the insertion sort algorithm
clock_t start_time = clock();
insertion_sort(create_list(10000));
clock_t end_time = clock();

    // Print the time taken
printf("Time taken for insertion sort: %.2f seconds", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}