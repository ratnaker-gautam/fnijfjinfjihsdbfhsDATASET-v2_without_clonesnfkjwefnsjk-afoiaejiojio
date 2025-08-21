//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[50];
} Student;

void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(Student arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d. %s\n", arr[i].id, arr[i].name);
    }
}

int partition(Student arr[], int low, int high) {
    int pivot = arr[high].id;
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].id <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(Student arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));

    Student students[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE; i++) {
        students[i].id = rand() % 100 + 1;
        sprintf(students[i].name, "Student %d", students[i].id);
    }

    quickSort(students, 0, MAX_SIZE - 1);

    printf("\nStudents before sorting:\n");
    printArray(students, MAX_SIZE);

    printf("\nStudents after sorting:\n");
    printArray(students, MAX_SIZE);

    return 0;
}