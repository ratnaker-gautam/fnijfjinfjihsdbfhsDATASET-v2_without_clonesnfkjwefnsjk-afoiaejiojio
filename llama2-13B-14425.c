//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define ARRAY_SIZE 100

// Define a struct to represent the data we'll be sorting
struct data {
    char name[MAX_LENGTH];
    int age;
};

// Define a function to compare two structs
int compare(const void *a, const void *b) {
    struct data *da = (struct data *)a;
    struct data *db = (struct data *)b;
    if (strcmp(da->name, db->name) == 0) {
        return da->age - db->age;
    } else {
        return strcmp(da->name, db->name);
    }
}

int main() {
    // Create an array of structs
    struct data arr[ARRAY_SIZE] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 40},
        {"Eve", 20},
        {"Frank", 45},
        {"Grace", 30},
        {"Helen", 25},
        {"Ivy", 35},
        {"Jim", 40},
        {"Kate", 20},
        {"Lily", 30},
        {"Mike", 45},
        {"Nancy", 35},
        {"Oliver", 30},
        {"Pam", 25},
        {"Quinn", 40},
        {"Rachel", 20},
        {"Sam", 35},
        {"Tina", 30},
        {"Ursula", 45},
        {"Victor", 40},
        {"Wendy", 25},
        {"Xander", 30},
        {"Yvette", 35},
        {"Zelda", 45}
    };

    // Sort the array using quicksort
    quicksort(arr, 0, ARRAY_SIZE - 1);

    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%s %d\n", arr[i].name, arr[i].age);
    }

    return 0;
}

// Define a function to perform a quicksort
void quicksort(struct data *arr, int low, int high) {
    if (low < high) {
        int pivot = partition(arr, low, high);
        quicksort(arr, low, pivot - 1);
        quicksort(arr, pivot + 1, high);
    }
}

// Define a function to partition the array around a pivot element
int partition(struct data *arr, int low, int high) {
    struct data *pivot = arr + (low + high) / 2;
    int i = low - 1;
    int j = high + 1;

    // Find the first element greater than the pivot
    while (i < j) {
        while (arr[i].age < pivot->age) {
            i++;
        }
        while (arr[j].age > pivot->age) {
            j--;
        }
        if (i < j) {
            swap(arr, i, j);
            i++;
            j--;
        }
    }

    // If the pivot is the first element, then the partition is
    // simply the range of elements less than the pivot
    if (low == i) {
        return i;
    } else {
        return j;
    }
}

// Define a function to swap two elements in the array
void swap(struct data *arr, int i, int j) {
    struct data temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}