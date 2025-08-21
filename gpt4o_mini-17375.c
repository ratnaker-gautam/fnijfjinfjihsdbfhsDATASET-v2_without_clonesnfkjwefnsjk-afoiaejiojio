//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

typedef struct {
    int id;
    char name[30];
    float score;
} Student;

typedef struct {
    Student students[MAX];
    int count;
} StudentList;

void initializeList(StudentList *list) {
    list->count = 0;
}

void addStudent(StudentList *list, int id, const char *name, float score) {
    if (list->count >= MAX) {
        printf("Cannot add more students, list is full.\n");
        return;
    }
    list->students[list->count].id = id;
    strncpy(list->students[list->count].name, name, sizeof(list->students[list->count].name) - 1);
    list->students[list->count].name[sizeof(list->students[list->count].name) - 1] = '\0';
    list->students[list->count].score = score;
    list->count++;
}

void displayStudents(const StudentList *list) {
    printf("%-5s %-30s %-5s\n", "ID", "Name", "Score");
    printf("---------------------------------------\n");
    for (int i = 0; i < list->count; i++) {
        printf("%-5d %-30s %-5.2f\n", list->students[i].id, list->students[i].name, list->students[i].score);
    }
}

float calculateAverageScore(const StudentList *list) {
    float sum = 0.0f;
    for (int i = 0; i < list->count; i++) {
        sum += list->students[i].score;
    }
    return list->count > 0 ? sum / list->count : 0.0f;
}

void saveToFile(const StudentList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%d,%s,%f\n", list->students[i].id, list->students[i].name, list->students[i].score);
    }
    fclose(file);
}

void loadFromFile(StudentList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for reading.\n");
        return;
    }
    initializeList(list);
    while (!feof(file) && list->count < MAX) {
        Student student;
        fscanf(file, "%d,%29[^,],%f\n", &student.id, student.name, &student.score);
        addStudent(list, student.id, student.name, student.score);
    }
    fclose(file);
}

void visualizeScores(const StudentList *list) {
    printf("\nScore Visualization:\n");

    for (int i = 0; i < list->count; i++) {
        printf("%s: ", list->students[i].name);
        int stars = (int)(list->students[i].score / 10);
        for (int j = 0; j < stars; j++) {
            printf("*");
        }
        printf(" (%.2f)\n", list->students[i].score);
    }
}

int main() {
    StudentList studentList;
    char filename[] = "students.txt";
    initializeList(&studentList);

    addStudent(&studentList, 1, "Alice", 88.5);
    addStudent(&studentList, 2, "Bob", 92.0);
    addStudent(&studentList, 3, "Charlie", 78.0);
    addStudent(&studentList, 4, "Diana", 85.0);
    addStudent(&studentList, 5, "Edward", 95.5);

    printf("Student List:\n");
    displayStudents(&studentList);
    printf("Average Score: %.2f\n", calculateAverageScore(&studentList));
    
    saveToFile(&studentList, filename);
    printf("Students saved to %s\n", filename);
    
    StudentList loadedList;
    loadFromFile(&loadedList, filename);
    printf("\nLoaded Student List from file:\n");
    displayStudents(&loadedList);
    
    visualizeScores(&loadedList);
    
    return 0;
}