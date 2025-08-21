//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 10

// Structure to hold the names and weights of the knights
typedef struct {
    char name[20];
    int weight;
} knight_t;

// Function to sort the knights by weight
void sort_knights(knight_t arr[ARRAY_SIZE]) {
    int i, j, min_idx;
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[j].weight < arr[min_idx].weight) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap_knights(arr, i, min_idx);
        }
    }
}

// Function to swap two knights in the array
void swap_knights(knight_t arr[ARRAY_SIZE], int i, int j) {
    knight_t temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Main function
int main() {
    knight_t arr[ARRAY_SIZE] = {
        "Sir Lancelot", 100,
        "Sir Gawain", 80,
        "Sir Percival", 70,
        "Sir Galahad", 60,
        "Sir Bors", 50,
        "Sir Gareth", 40,
        "Sir Tristan", 30,
        "Sir Bedivere", 20,
        "Sir Griswold", 10
    };

    sort_knights(arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d. %s\n", i + 1, arr[i].name);
    }

    return 0;
}