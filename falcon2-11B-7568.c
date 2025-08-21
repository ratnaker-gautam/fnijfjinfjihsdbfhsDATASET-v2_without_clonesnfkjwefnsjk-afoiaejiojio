//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Exam {
    int id;
    char name[100];
    int duration;
    int max_marks;
    int total_marks;
    int current_marks;
};

struct Student {
    int id;
    char name[100];
    int total_marks;
    int current_marks;
    int attempted_questions;
};

void display_exam_details(struct Exam* exam) {
    printf("Exam ID: %d\n", exam->id);
    printf("Exam Name: %s\n", exam->name);
    printf("Duration: %d minutes\n", exam->duration);
    printf("Maximum Marks: %d\n", exam->max_marks);
    printf("Total Marks: %d\n", exam->total_marks);
    printf("Current Marks: %d\n", exam->current_marks);
}

void display_student_details(struct Student* student) {
    printf("Student ID: %d\n", student->id);
    printf("Student Name: %s\n", student->name);
    printf("Total Marks: %d\n", student->total_marks);
    printf("Current Marks: %d\n", student->current_marks);
    printf("Attempted Questions: %d\n", student->attempted_questions);
}

int main() {
    struct Exam exam1;
    struct Exam exam2;

    exam1.id = 1;
    strcpy(exam1.name, "Math");
    exam1.duration = 60;
    exam1.max_marks = 100;
    exam1.total_marks = 70;
    exam1.current_marks = 60;

    exam2.id = 2;
    strcpy(exam2.name, "Science");
    exam2.duration = 90;
    exam2.max_marks = 150;
    exam2.total_marks = 120;
    exam2.current_marks = 80;

    struct Student student1;
    struct Student student2;

    student1.id = 1;
    strcpy(student1.name, "John");
    student1.total_marks = 200;
    student1.current_marks = 160;
    student1.attempted_questions = 2;

    student2.id = 2;
    strcpy(student2.name, "Jane");
    student2.total_marks = 250;
    student2.current_marks = 180;
    student2.attempted_questions = 3;

    display_exam_details(&exam1);
    display_exam_details(&exam2);
    display_student_details(&student1);
    display_student_details(&student2);

    return 0;
}