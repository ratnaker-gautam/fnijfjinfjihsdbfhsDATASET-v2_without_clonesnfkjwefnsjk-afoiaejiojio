//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct student {
    char name[50];
    int roll_no;
    int marks[5];
};

struct exam {
    char title[50];
    struct student students[100];
    int num_students;
};

void print_student_info(struct student *student) {
    printf("Name: %s\nRoll No: %d\nMarks: ", student->name, student->roll_no);
    for (int i = 0; i < 5; i++) {
        printf("%d ", student->marks[i]);
    }
    printf("\n");
}

void print_exam_info(struct exam *exam) {
    printf("Title: %s\n", exam->title);
    printf("Students: ");
    for (int i = 0; i < exam->num_students; i++) {
        printf("%s ", exam->students[i].name);
    }
    printf("\n");
}

int main() {
    struct exam exam;
    exam.title[0] = 'O';
    exam.title[1] = 'N';
    exam.title[2] = 'L';
    exam.title[3] = 'I';
    exam.title[4] = '\0';
    exam.num_students = 5;
    struct student student1;
    student1.name[0] = 'A';
    student1.name[1] ='m';
    student1.name[2] = 'a';
    student1.name[3] = 'n';
    student1.name[4] = 'd';
    student1.name[5] = '\0';
    student1.roll_no = 1;
    student1.marks[0] = 85;
    student1.marks[1] = 90;
    student1.marks[2] = 80;
    student1.marks[3] = 95;
    student1.marks[4] = 85;
    exam.students[0] = student1;
    struct student student2;
    student2.name[0] = 'B';
    student2.name[1] = 'o';
    student2.name[2] = 'b';
    student2.name[3] = 'y';
    student2.name[4] = '\0';
    student2.roll_no = 2;
    student2.marks[0] = 70;
    student2.marks[1] = 75;
    student2.marks[2] = 80;
    student2.marks[3] = 85;
    student2.marks[4] = 90;
    exam.students[1] = student2;
    struct student student3;
    student3.name[0] = 'C';
    student3.name[1] = 'h';
    student3.name[2] = 'r';
    student3.name[3] = 'i';
    student3.name[4] ='s';
    student3.name[5] = '\0';
    student3.roll_no = 3;
    student3.marks[0] = 65;
    student3.marks[1] = 70;
    student3.marks[2] = 75;
    student3.marks[3] = 80;
    student3.marks[4] = 85;
    exam.students[2] = student3;
    struct student student4;
    student4.name[0] = 'D';
    student4.name[1] = 'e';
    student4.name[2] = 'e';
    student4.name[3] = 'p';
    student4.name[4] = '\0';
    student4.roll_no = 4;
    student4.marks[0] = 60;
    student4.marks[1] = 65;
    student4.marks[2] = 70;
    student4.marks[3] = 75;
    student4.marks[4] = 80;
    exam.students[3] = student4;
    struct student student5;
    student5.name[0] = 'E';
    student5.name[1] = 'n';
    student5.name[2] = 'g';
    student5.name[3] = 'l';
    student5.name[4] = 'i';
    student5.name[5] = '\0';
    student5.roll_no = 5;
    student5.marks[0] = 55;
    student5.marks[1] = 60;
    student5.marks[2] = 65;
    student5.marks[3] = 70;
    student5.marks[4] = 75;
    exam.students[4] = student5;
    printf("Title: Online Examination\n");
    printf("Students:\n");
    for (int i = 0; i < exam.num_students; i++) {
        print_student_info(&exam.students[i]);
        printf("\n");
    }
    printf("\n");
    return 0;
}