//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define WORD_LENGTH 50

typedef struct {
    int id;
    char name[WORD_LENGTH];
} Student;

void swap(Student* a, Student* b) {
    Student temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void printStudents(Student students[]) {
    int i;
    for (i = 0; i < MAX; i++) {
        printf("%d. %s\n", students[i].id, students[i].name);
    }
}

int partition(Student students[], int low, int high) {
    int pivot = students[high].id;
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (students[j].id < pivot) {
            i++;
            swap(&students[i], &students[j]);
        }
    }
    swap(&students[i + 1], &students[high]);
    return i + 1;
}

void quickSort(Student students[], int low, int high) {
    if (low < high) {
        int pi = partition(students, low, high);
        quickSort(students, low, pi - 1);
        quickSort(students, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    Student students[MAX];

    printf("Welcome to the Random Student Sorting Program!\n");

    for (int i = 0; i < MAX; i++) {
        students[i].id = rand() % 100 + 1;
        int nameLength = rand() % 10 + 5;
        students[i].name[0] = 'S';
        students[i].name[1] = 't';
        students[i].name[2] = 'u';
        students[i].name[3] = 'd';
        students[i].name[4] = 'e';
        students[i].name[5] = 'n';
        students[i].name[6] = 't';

        for (int j = 0; j < nameLength - 5; j++) {
            students[i].name[j + 7] = 'a' + (rand() % 26);
        }
        students[i].name[nameLength] = '\0';
    }

    printf("Before Sorting:\n");
    printStudents(students);

    quickSort(students, 0, MAX - 1);

    printf("\nAfter Sorting:\n");
    printStudents(students);

    return 0;
}