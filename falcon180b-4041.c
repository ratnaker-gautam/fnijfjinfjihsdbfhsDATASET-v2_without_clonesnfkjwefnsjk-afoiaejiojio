//Falcon-180B DATASET v1.0 Category: Sorting ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

// define the structure of the data to be sorted
typedef struct {
    int id;
    char name[50];
} Data;

// function to compare two data elements
int compare(const void *a, const void *b) {
    Data *da = (Data *)a;
    Data *db = (Data *)b;
    if (da->id == db->id) {
        return 0;
    } else if (da->id > db->id) {
        return 1;
    } else {
        return -1;
    }
}

// function to swap two data elements
void swap(Data *a, Data *b) {
    Data temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

// function to partition the data
int partition(Data arr[], int low, int high) {
    Data pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].id < pivot.id) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// function to perform the quicksort algorithm
void quicksort(Data arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

// function to generate random data
void generateRandomData(Data arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i].id = rand() % 1000;
        sprintf(arr[i].name, "Data %d", arr[i].id);
    }
}

// function to print the data
void printData(Data arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d - %s\n", arr[i].id, arr[i].name);
    }
}

int main() {
    int size = 10;
    Data arr[MAX_SIZE];
    generateRandomData(arr, size);
    printf("Unsorted Data:\n");
    printData(arr, size);
    quicksort(arr, 0, size - 1);
    printf("\nSorted Data:\n");
    printData(arr, size);
    return 0;
}