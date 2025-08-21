//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>
#include <complex.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    char name[50];
    float score;
} Student;

void bubbleSort(Student arr[], int n)
{
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].score < arr[j + 1].score) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main()
{
    int n;
    printf("Enter the number of students: ");
    scanf("%d", &n);

    Student arr[n];

    for (int i = 0; i < n; i++) {
        printf("Enter the ID of student %d: ", i + 1);
        scanf("%d", &arr[i].id);

        printf("Enter the name of student %d: ", i + 1);
        scanf(" %[^\n]", arr[i].name);

        printf("Enter the score of student %d: ", i + 1);
        scanf("%f", &arr[i].score);
    }

    bubbleSort(arr, n);

    printf("\nSorted students by score:\n");

    for (int i = 0; i < n; i++) {
        printf("ID: %d\nName: %s\nScore: %.2f\n", arr[i].id, arr[i].name, arr[i].score);
    }

    return 0;
}