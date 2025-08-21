//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float grade;
} Student;

void loadData(const char *filename, Student students[], int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (fscanf(file, "%49s %f", students[*count].name, &students[*count].grade) == 2) {
        (*count)++;
        if (*count >= MAX_STUDENTS) {
            break; // Prevent overflow
        }
    }
    fclose(file);
}

void analyzeGrades(Student students[], int count) {
    printf("Students needing additional support (Grade < 60):\n");
    for (int i = 0; i < count; i++) {
        if (students[i].grade < 60.0) {
            printf("Name: %s, Grade: %.2f\n", students[i].name, students[i].grade);
        }
    }
}

void printSummary(Student students[], int count) {
    float total = 0.0;
    float highest = 0.0, lowest = 100.0;
    for (int i = 0; i < count; i++) {
        total += students[i].grade;
        if (students[i].grade > highest) {
            highest = students[i].grade;
        }
        if (students[i].grade < lowest) {
            lowest = students[i].grade;
        }
    }
    
    float average = total / count;
    printf("\nSummary of Grades:\n");
    printf("Average Grade: %.2f\n", average);
    printf("Highest Grade: %.2f\n", highest);
    printf("Lowest Grade: %.2f\n", lowest);
}

int main() {
    Student students[MAX_STUDENTS];
    int count;
    
    loadData("student_grades.txt", students, &count);
    analyzeGrades(students, count);
    printSummary(students, count);
    
    return 0;
}