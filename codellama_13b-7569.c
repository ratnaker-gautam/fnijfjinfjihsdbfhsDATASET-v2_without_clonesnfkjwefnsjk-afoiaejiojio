//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Structure to store a record of a person
typedef struct {
    char name[30];
    int age;
} Person;

// Function to sort an array of Person structures by name
void sortByName(Person* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(arr[i].name, arr[j].name) > 0) {
                Person temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Function to sort an array of Person structures by age
void sortByAge(Person* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i].age > arr[j].age) {
                Person temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main() {
    Person arr[] = {{ "Alice", 25 }, { "Bob", 30 }, { "Charlie", 20 }, { "David", 25 }};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%s, %d\n", arr[i].name, arr[i].age);
    }

    sortByName(arr, n);

    printf("\nSorted array by name: \n");
    for (int i = 0; i < n; i++) {
        printf("%s, %d\n", arr[i].name, arr[i].age);
    }

    sortByAge(arr, n);

    printf("\nSorted array by age: \n");
    for (int i = 0; i < n; i++) {
        printf("%s, %d\n", arr[i].name, arr[i].age);
    }

    return 0;
}