//Falcon-180B DATASET v1.0 Category: Sorting ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 1000

typedef struct {
    char name[MAX_SIZE];
    int age;
} person;

void paranoid_sort(person arr[], int n) {
    int i, j;
    person temp;
    bool swapped;
    do {
        swapped = false;
        for (i = 0; i < n - 1; i++) {
            if (strcmp(arr[i].name, arr[i + 1].name) > 0) {
                temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                swapped = true;
            }
        }
    } while (swapped);
}

int main() {
    int n;
    printf("Enter the number of people: ");
    scanf("%d", &n);

    person arr[n];

    printf("Enter the details of people:\n");
    for (int i = 0; i < n; i++) {
        printf("Name: ");
        scanf("%s", arr[i].name);
        printf("Age: ");
        scanf("%d", &arr[i].age);
    }

    paranoid_sort(arr, n);

    printf("Sorted by name:\n");
    for (int i = 0; i < n; i++) {
        printf("%s (%d years old)\n", arr[i].name, arr[i].age);
    }

    return 0;
}