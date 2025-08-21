//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50

typedef struct {
    int student_id;
    char name[50];
    float gpa;
} Student;

Student students[MAX_STUDENTS];
int num_students = 0;

void init_database() {
    students[num_students++] = (Student) { 1, "John Doe", 3.5 };
    students[num_students++] = (Student) { 2, "Jane Doe", 3.8 };
}

void insert_student(Student student) {
    if (num_students >= MAX_STUDENTS) {
        printf("Database is full.\n");
        return;
    }
    students[num_students++] = student;
}

Student search_student_by_id(int id) {
    for (int i = 0; i < num_students; ++i) {
        if (students[i].student_id == id) {
            return students[i];
        }
    }
    Student empty;
    return empty;
}

void delete_student_by_id(int id) {
    Student student_to_delete;
    for (int i = 0; i < num_students; ++i) {
        if (students[i].student_id == id) {
            student_to_delete = students[i];
            for (int j = i; j < num_students - 1; ++j) {
                students[j] = students[j + 1];
            }
            --num_students;
            break;
        }
    }
}

int main() {
    init_database();

    Student new_student = { 3, "Bob Smith", 3.7 };
    insert_student(new_student);

    Student found_student = search_student_by_id(1);
    if (strcmp(found_student.name, "John Doe") == 0) {
        printf("Found student with ID %d and name %s.\n", found_student.student_id, found_student.name);
    } else {
        printf("Student not found.\n");
    }

    delete_student_by_id(2);

    Student student_to_search = { 0 };
    student_to_search.student_id = 1;
    if (strcmp(student_to_search.name, "John Doe") == 0) {
        Student found = search_student_by_id(student_to_search.student_id);
        printf("Found student with ID %d and name %s.\n", found.student_id, found.name);
    } else {
        printf("Student not found.\n");
    }

    return 0;
}