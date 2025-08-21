//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a student
typedef struct {
    char name[50];
    int age;
    float gpa;
} student;

// Define the comparison function for sorting students by name
int compare_students_by_name(const void *a, const void *b) {
    const student *student1 = (const student *)a;
    const student *student2 = (const student *)b;

    return strcmp(student1->name, student2->name);
}

// Define the comparison function for sorting students by age
int compare_students_by_age(const void *a, const void *b) {
    const student *student1 = (const student *)a;
    const student *student2 = (const student *)b;

    return student1->age - student2->age;
}

// Define the comparison function for sorting students by gpa
int compare_students_by_gpa(const void *a, const void *b) {
    const student *student1 = (const student *)a;
    const student *student2 = (const student *)b;

    return student1->gpa - student2->gpa;
}

// Print the students in the array
void print_students(student *students, int num_students) {
    for (int i = 0; i < num_students; i++) {
        printf("%s, %d, %.2f\n", students[i].name, students[i].age, students[i].gpa);
    }
}

int main() {
    // Create an array of students
    student students[] = {
        {"Alice", 20, 3.5},
        {"Bob", 21, 3.0},
        {"Carol", 22, 3.8},
        {"Dave", 23, 3.2},
        {"Eve", 24, 3.9}
    };

    // Get the number of students in the array
    int num_students = sizeof(students) / sizeof(students[0]);

    // Sort the students by name
    qsort(students, num_students, sizeof(student), compare_students_by_name);

    // Print the students sorted by name
    printf("Students sorted by name:\n");
    print_students(students, num_students);

    // Sort the students by age
    qsort(students, num_students, sizeof(student), compare_students_by_age);

    // Print the students sorted by age
    printf("Students sorted by age:\n");
    print_students(students, num_students);

    // Sort the students by gpa
    qsort(students, num_students, sizeof(student), compare_students_by_gpa);

    // Print the students sorted by gpa
    printf("Students sorted by gpa:\n");
    print_students(students, num_students);

    return 0;
}