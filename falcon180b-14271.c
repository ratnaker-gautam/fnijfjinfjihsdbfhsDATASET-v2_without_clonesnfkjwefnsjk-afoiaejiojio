//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10000

typedef struct {
    char *name;
    int age;
    float height;
} Person;

int compare(const void *a, const void *b) {
    Person *p1 = (Person *)a;
    Person *p2 = (Person *)b;
    return strcmp(p1->name, p2->name);
}

void swap(Person *a, Person *b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Person *arr, int low, int high) {
    Person pivot = arr[(low + high) / 2];
    while (low <= high) {
        while (strcmp(arr[low].name, pivot.name) < 0)
            low++;
        while (strcmp(arr[high].name, pivot.name) > 0)
            high--;
        if (low <= high) {
            swap(&arr[low], &arr[high]);
            low++;
            high--;
        }
    }
    return low;
}

void quicksort(Person *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    Person arr[] = {{"Alice", 25, 1.65}, {"Bob", 30, 1.80}, {"Charlie", 20, 1.75}};
    int n = sizeof(arr) / sizeof(arr[0]);
    quicksort(arr, 0, n - 1);
    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%s %d %.2f\n", arr[i].name, arr[i].age, arr[i].height);
    }
    return 0;
}