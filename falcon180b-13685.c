//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int age;
} Person;

void printPerson(Person* p) {
    printf("Name: %s, Age: %d\n", p->name, p->age);
}

void swap(Person* a, Person* b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Person arr[], int low, int high) {
    Person pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (strcmp(arr[j].name, pivot.name) < 0) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quicksort(Person arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    Person people[] = {{"Alice", 25}, {"Bob", 30}, {"Charlie", 20}, {"David", 28}};
    int n = sizeof(people) / sizeof(people[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printPerson(&people[i]);
    }

    quicksort(people, 0, n - 1);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++) {
        printPerson(&people[i]);
    }

    return 0;
}