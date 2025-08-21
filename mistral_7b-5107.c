//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_SUBJECTS 5
#define MAX_GRADE_LENGTH 10

typedef struct {
    char name[MAX_GRADE_LENGTH];
    int grades[MAX_SUBJECTS];
} Student;

void read_data(Student students[], int* num_students);
void calculate_average(Student student);
void print_student_data(Student student);

int main() {
    Student students[MAX_STUDENTS];
    int num_students = 0;

    read_data(students, &num_students);

    for (int i = 0; i < num_students; i++) {
        calculate_average(students[i]);
        print_student_data(students[i]);
        printf("\n");
    }

    return 0;
}

void read_data(Student students[], int* num_students) {
    char filename[MAX_GRADE_LENGTH] = "students.txt";
    FILE* file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fscanf(file, "%s%*c", students[*num_students].name) != EOF) {
        for (int i = 0; i < MAX_SUBJECTS; i++) {
            fscanf(file, "%d%*c", &students[*num_students].grades[i]);
        }
        (*num_students)++;
    }

    fclose(file);
}

void calculate_average(Student student) {
    int sum = 0;

    for (int i = 0; i < MAX_SUBJECTS; i++) {
        sum += student.grades[i];
    }

    student.grades[MAX_SUBJECTS] = sum / MAX_SUBJECTS;
}

void print_student_data(Student student) {
    printf("Name: %s\n", student.name);

    for (int i = 0; i < MAX_SUBJECTS + 1; i++) {
        printf("Subject %d: %d\n", i + 1, student.grades[i]);
    }

    printf("Average grade: %d\n", student.grades[MAX_SUBJECTS]);
}