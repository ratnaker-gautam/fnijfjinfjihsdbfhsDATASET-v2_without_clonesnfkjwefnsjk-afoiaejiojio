//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_GRADES 5

// Define a struct to store student information
typedef struct {
    char name[MAX_NAME_LEN];
    int ages;
    double gpa;
} student_t;

// Function to calculate the average GPA
double calculate_avg_gpa(student_t *students, int num_students) {
    double total_gpa = 0;
    int i;

    for (i = 0; i < num_students; i++) {
        total_gpa += students[i].gpa;
    }

    return total_gpa / num_students;
}

// Function to print the list of students
void print_students(student_t *students, int num_students) {
    int i;

    for (i = 0; i < num_students; i++) {
        printf("%s %d %4.2f\n", students[i].name, students[i].ages, students[i].gpa);
    }
}

int main() {
    // Define an array of student structures
    student_t students[MAX_GRADES] = {
        {"Alice", 18, 3.8},
        {"Bob", 20, 3.5},
        {"Charlie", 22, 3.2},
        {"David", 19, 3.9},
        {"Eve", 21, 3.6}
    };

    // Calculate the average GPA
    double avg_gpa = calculate_avg_gpa(students, MAX_GRADES);

    // Print the list of students
    print_students(students, MAX_GRADES);

    // Print the average GPA
    printf("Average GPA: %4.2f\n", avg_gpa);

    return 0;
}