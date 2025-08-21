//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[20];
} Person;

void bubbleSort(Person arr[], int n) {
    bool swapped;
    for (int j = 0; j < n - 1; j++) {
        swapped = false;
        for (int i = 0; i < n - j - 1; i++) {
            if (arr[i].id > arr[i + 1].id) {
                Person temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                strcpy(temp.name, arr[i].name);
                strcpy(arr[i].name, arr[i + 1].name);
                swapped = true;
            }
        }
        // If no two elements were swapped in the inner loop, then the array is already sorted
        if (swapped == false) {
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Person people[MAX_SIZE];

    printf("Welcome to the Magical Sorting Hat!\n");
    printf("Let's see who will be the bravest Gryffindor or the wisest Slytherin.\n");

    for (int i = 0; i < MAX_SIZE; i++) {
        people[i].id = rand() % 101;
        sprintf(people[i].name, "Student %d", i + 1);
        printf("Sorting Hat: You are %s with the Sorting Hat number %d.\n", people[i].name, people[i].id);
    }

    clock_t start = clock();
    bubbleSort(people, MAX_SIZE);
    clock_t end = clock();

    printf("\nThe Sorting Hat has sorted the students according to their bravery or wisdom.\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%s is now in position %d with the Sorting Hat number %d.\n", people[i].name, i + 1, people[i].id);
    }

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nThe Sorting Hat took %.2f seconds to sort the students.\n", time_taken);

    return 0;
}