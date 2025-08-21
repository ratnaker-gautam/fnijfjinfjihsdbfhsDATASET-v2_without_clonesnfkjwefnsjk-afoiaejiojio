//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
} Student;

void swap(Student* a, Student* b) {
    Student temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void sortStudents(Student arr[], int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main() {
    int n;
    printf("Enter number of students: ");
    scanf("%d", &n);

    Student students[n];

    for (int i = 0; i < n; i++) {
        printf("\nEnter student %d details:\n", i + 1);
        printf("ID: ");
        scanf("%d", &students[i].id);
        fflush(stdin);
        printf("Name: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        strtok(students[i].name, "\n");

        sortStudents(students, n);
    }

    printf("\nSorted Students:\n");
    for (int i = 0; i < n; i++) {
        printf("\nID: %d | Name: %s", students[i].id, students[i].name);
    }

    return 0;
}