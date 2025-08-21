//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store student data
typedef struct {
    char name[50];
    int roll_no;
    int marks;
} student;

// Function to compare two students based on their marks
int compare_students(const void *a, const void *b) {
    student *s1 = (student *)a;
    student *s2 = (student *)b;
    return s2->marks - s1->marks;
}

// Function to print student data
void print_student(student s) {
    printf("Name: %s\n", s.name);
    printf("Roll No: %d\n", s.roll_no);
    printf("Marks: %d\n\n", s.marks);
}

// Main function
int main() {
    // Initialize an array of students
    student students[] = {
        {"Alice", 1, 95},
        {"Bob", 2, 85},
        {"Carol", 3, 90},
        {"Dave", 4, 80},
        {"Eve", 5, 92}
    };

    // Get the number of students
    int num_students = sizeof(students) / sizeof(students[0]);

    // Sort the students based on their marks
    qsort(students, num_students, sizeof(student), compare_students);

    // Print the sorted list of students
    printf("Sorted list of students:\n");
    for (int i = 0; i < num_students; i++) {
        student s=students[i];
        print_student(s);
        
    }
    
    return 0;
}