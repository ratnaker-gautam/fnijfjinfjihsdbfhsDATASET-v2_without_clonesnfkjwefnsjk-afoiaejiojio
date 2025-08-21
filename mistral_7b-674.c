//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SIZE 100
#define NUM_ELEMENTS 10

typedef struct {
    char name[20];
    int age;
} Person;

void print_array(const char *title, Person arr[], int size) {
    printf("\n%s:\n", title);
    for (int i = 0; i < size; i++) {
        printf("%s (%d years old)\n", arr[i].name, arr[i].age);
    }
}

void swap(Person *a, Person *b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Person arr[], int low, int high) {
    int pivot = arr[high].age;
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].age < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quick_sort(Person arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));

    Person people[NUM_ELEMENTS];

    for (int i = 0; i < NUM_ELEMENTS; i++) {
        strcpy(people[i].name, "Name");
        people[i].age = rand() % 50 + 1;
    }

    quick_sort(people, 0, NUM_ELEMENTS - 1);
    print_array("Before sorting:", people, NUM_ELEMENTS);

    for (int i = 0; i < NUM_ELEMENTS / 2; i++) {
        Person temp = people[i];
        people[i] = people[NUM_ELEMENTS - i - 1];
        people[NUM_ELEMENTS - i - 1] = temp;
    }

    print_array("After reversing half the array:", people, NUM_ELEMENTS);

    int key;
    printf("\nEnter an age to find names older than: ");
    scanf("%d", &key);

    printf("\nNames older than %d years:\n", key);
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (people[i].age > key)
            printf("%s (%d years old)\n", people[i].name, people[i].age);
    }

    return 0;
}