//Falcon-180B DATASET v1.0 Category: Sorting ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of the data to be sorted
typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

// Define the function to compare two students
int compare_students(const void *a, const void *b) {
    const Student *student1 = (const Student *)a;
    const Student *student2 = (const Student *)b;
    
    // First, compare by age
    if (student1->age < student2->age) {
        return -1;
    } else if (student1->age > student2->age) {
        return 1;
    } else {
        // If ages are equal, compare by grade
        if (student1->grade < student2->grade) {
            return -1;
        } else if (student1->grade > student2->grade) {
            return 1;
        } else {
            // If grades are also equal, compare by name
            return strcmp(student1->name, student2->name);
        }
    }
}

// Define the function to print a student
void print_student(const Student *student) {
    printf("%s (%d years old) - Grade: %.2f\n", student->name, student->age, student->grade);
}

// Define the main function
int main() {
    // Initialize the data
    Student students[] = {
        {"Alice", 18, 90.5},
        {"Bob", 19, 85.3},
        {"Charlie", 20, 92.7},
        {"David", 18, 88.9},
        {"Eve", 19, 91.2}
    };
    int num_students = sizeof(students) / sizeof(students[0]);
    
    // Sort the data
    qsort(students, num_students, sizeof(students[0]), compare_students);
    
    // Print the sorted data
    printf("Sorted by age, then grade, then name:\n");
    for (int i = 0; i < num_students; i++) {
        print_student(&students[i]);
    }
    
    return 0;
}