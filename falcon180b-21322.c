//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
} Person;

int compare(const void *a, const void *b) {
    Person *person1 = (Person *)a;
    Person *person2 = (Person *)b;

    if (person1->id < person2->id) {
        return -1;
    } else if (person1->id > person2->id) {
        return 1;
    } else {
        return 0;
    }
}

void swap(Person *a, Person *b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

void quicksort(Person *arr, int left, int right) {
    int i = left, j = right;
    Person pivot = arr[(left + right) / 2];

    while (i <= j) {
        while (arr[i].id < pivot.id) {
            i++;
        }
        while (arr[j].id > pivot.id) {
            j--;
        }
        if (i <= j) {
            swap(&arr[i], &arr[j]);
            i++;
            j--;
        }
    }

    if (left < j) {
        quicksort(arr, left, j);
    }
    if (i < right) {
        quicksort(arr, i, right);
    }
}

int main() {
    Person arr[10] = {
        {1, "John", 25},
        {2, "Jane", 30},
        {3, "Bob", 20},
        {4, "Alice", 28},
        {5, "Charlie", 22},
        {6, "David", 35},
        {7, "Eve", 40},
        {8, "Frank", 27},
        {9, "Grace", 32},
        {10, "Harry", 29}
    };

    int n = sizeof(arr) / sizeof(arr[0]);

    quicksort(arr, 0, n - 1);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d %s %d\n", arr[i].id, arr[i].name, arr[i].age);
    }

    return 0;
}