//GEMINI-pro DATASET v1.0 Category: Educational ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// A structure to store a student's data
struct Student {
    char name[50];
    int roll_no;
    float marks;
};

// A function to print the data of a student
void printStudent(struct Student student) {
    printf("Name: %s\n", student.name);
    printf("Roll No: %d\n", student.roll_no);
    printf("Marks: %.2f\n", student.marks);
}

// A function to compare two students based on their marks
int compareStudents(struct Student student1, struct Student student2) {
    return student1.marks > student2.marks;
}

// A function to sort an array of students based on their marks
void sortStudents(struct Student students[], int num_students) {
    for (int i = 0; i < num_students - 1; i++) {
        for (int j = i + 1; j < num_students; j++) {
            if (compareStudents(students[i], students[j])) {
                struct Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

int main() {
    // An array of students
    struct Student students[] = {
        {"Alice", 1, 95.0},
        {"Bob", 2, 90.0},
        {"Charlie", 3, 85.0},
        {"Dave", 4, 80.0},
        {"Eve", 5, 75.0}
    };

    // The number of students
    int num_students = sizeof(students) / sizeof(students[0]);

    // Sort the students based on their marks
    sortStudents(students, num_students);

    // Print the sorted students
    printf("The sorted students are:\n");
    for (int i = 0; i < num_students; i++) {
        printStudent(students[i]);
        printf("\n");
    }

    return 0;
}