//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 10

typedef struct {
    char name[MAX_LENGTH];
    int age;
} student;

void main() {
    int i, j, k, n, m;
    student s[10];
    char command[MAX_LENGTH];

    printf("Welcome to the Grateful Data Mining Program!\n");

    // Step 1: Data Collection
    printf("Please enter the number of students: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Student %d's name: ", i + 1);
        scanf("%s", s[i].name);
        printf("Student %d's age: ", i + 1);
        scanf("%d", &s[i].age);
    }

    // Step 2: Data Cleaning
    for (i = 0; i < n; i++) {
        if (strlen(s[i].name) < MIN_LENGTH) {
            printf("Error: Student %d's name is too short (%s). Please enter a name with at least %d characters.\n", i + 1, s[i].name, MIN_LENGTH);
            continue;
        }
        if (s[i].age < 0 || s[i].age > 100) {
            printf("Error: Student %d's age is out of range (%d). Please enter an age between 0 and 100.\n", i + 1, s[i].age);
            continue;
        }
    }

    // Step 3: Data Preprocessing
    for (i = 0; i < n; i++) {
        s[i].name[strcspn(s[i].name, " ") - 1] = '\0'; // Remove trailing spaces
        s[i].name[strcspn(s[i].name, "\n") - 1] = '\0'; // Remove newline characters
    }

    // Step 4: Data Mining
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(s[i].name, s[j].name) == 0) {
                printf("Error: Duplicate student name found (%s). Please enter unique names.\n", s[i].name);
                break;
            }
        }
    }

    // Step 5: Data Visualization
    for (i = 0; i < n; i++) {
        printf("%d. %s (%d years old)\n", i + 1, s[i].name, s[i].age);
    }

    // Step 6: Data Analysis
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (s[i].age > s[j].age) {
                printf("Student %d is older than student %d.\n", i + 1, j + 1);
            } else if (s[i].age < s[j].age) {
                printf("Student %d is younger than student %d.\n", i + 1, j + 1);
            } else {
                printf("Student %d and student %d are the same age.\n", i + 1, j + 1);
            }
        }
    }

    // Step 7: Data Summarization
    for (i = 0; i < n; i++) {
        printf("Average age of students: %f\n", (double)i / n * (double)s[i].age);
    }

    // Step 8: Data Prediction
    for (i = 0; i < n; i++) {
        printf("Predicted age of student %d: %d\n", i + 1, (int)(s[i].age * 1.1));
    }

    return 0;
}