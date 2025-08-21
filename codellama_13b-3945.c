//Code Llama-13B DATASET v1.0 Category: Educational ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float gpa;
};

struct Course {
    char name[50];
    int credit_hours;
};

struct Grade {
    char grade[2];
};

struct StudentRecord {
    struct Student student;
    struct Course course;
    struct Grade grade;
};

void print_student_record(struct StudentRecord* record) {
    printf("Name: %s\n", record->student.name);
    printf("Age: %d\n", record->student.age);
    printf("GPA: %f\n", record->student.gpa);
    printf("Course: %s\n", record->course.name);
    printf("Credit Hours: %d\n", record->course.credit_hours);
    printf("Grade: %s\n", record->grade.grade);
}

int main() {
    struct StudentRecord record1 = {
        .student = {
            .name = "John Doe",
            .age = 25,
            .gpa = 3.5
        },
        .course = {
            .name = "CS101",
            .credit_hours = 3
        },
        .grade = {
            .grade = "A"
        }
    };

    struct StudentRecord record2 = {
        .student = {
            .name = "Jane Doe",
            .age = 22,
            .gpa = 3.75
        },
        .course = {
            .name = "CS102",
            .credit_hours = 4
        },
        .grade = {
            .grade = "B"
        }
    };

    print_student_record(&record1);
    print_student_record(&record2);

    return 0;
}