//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the student data structure
typedef struct Student {
    char name[20];
    int rollno;
    float marks[5];
} Student;

// Function to compare two students
int compareStudents(Student a, Student b) {
    return strcmp(a.name, b.name);
}

// Function to calculate the average marks of a student
float calculateAverageMarks(Student s) {
    float totalMarks = 0.0;
    for (int i = 0; i < 5; i++) {
        totalMarks += s.marks[i];
    }
    return totalMarks / 5.0;
}

// Function to display student details
void displayStudentDetails(Student s) {
    printf("Name: %s\n", s.name);
    printf("Roll No: %d\n", s.rollno);
    printf("Marks: ");
    for (int i = 0; i < 5; i++) {
        printf("%f ", s.marks[i]);
    }
    printf("\n");
    printf("Average Marks: %.2f\n", calculateAverageMarks(s));
}

int main() {
    // Create an array of students
    Student students[10];

    // Populate the students array
    for (int i = 0; i < 10; i++) {
        students[i].name[0] = 'a' + i;
        students[i].rollno = i + 1;
        students[i].marks[0] = 90.0;
        students[i].marks[1] = 80.0;
        students[i].marks[2] = 70.0;
        students[i].marks[3] = 60.0;
        students[i].marks[4] = 50.0;
    }

    // Sort the students array in descending order
    qsort(students, 10, sizeof(Student), compareStudents);

    // Display the sorted students
    for (int i = 0; i < 10; i++) {
        displayStudentDetails(students[i]);
    }

    return 0;
}