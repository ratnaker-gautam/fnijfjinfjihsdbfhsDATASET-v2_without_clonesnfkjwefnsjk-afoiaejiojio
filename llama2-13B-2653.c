//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

// Define a struct to represent a person's name and age
typedef struct {
    char name[20];
    int age;
} person_t;

// Define a function to generate a randomized list of people
void generate_list(person_t arr[ARRAY_SIZE]) {
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        // Generate a random name and age
        srand(time(NULL));
        strcpy(arr[i].name, "Person ");
        arr[i].age = rand() % 100 + 1;
    }
}

// Define a function to sort the list of people by age
void sort_by_age(person_t arr[ARRAY_SIZE]) {
    int i, j, min_index;
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        min_index = i;
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[j].age < arr[min_index].age) {
                min_index = j;
            }
        }
        if (min_index != i) {
            // Swap the two elements
            person_t temp = arr[min_index];
            arr[min_index] = arr[i];
            arr[i] = temp;
        }
    }
}

int main() {
    person_t arr[ARRAY_SIZE];
    generate_list(arr);
    sort_by_age(arr);
    // Print the sorted list
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d. %s\n", i + 1, arr[i].name);
    }
    return 0;
}