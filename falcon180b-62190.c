//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[MAX_SIZE];
    int id;
} Student;

void sort(Student arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(arr[i].name, arr[j].name) > 0) {
                Student temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void search(Student arr[], int n, char name[]) {
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(arr[i].name, name) == 0) {
            printf("Student ID: %d\n", arr[i].id);
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);

    Student arr[n];

    int i;
    for (i = 0; i < n; i++) {
        scanf("%s %d", arr[i].name, &arr[i].id);
    }

    sort(arr, n);

    char name[MAX_SIZE];
    printf("Enter name to search: ");
    scanf("%s", name);

    search(arr, n, name);

    return 0;
}