//Falcon-180B DATASET v1.0 Category: Educational ; Style: brave
#include <stdio.h>
#include <stdlib.h>

// Define a structure to represent a student
typedef struct {
    char name[50];
    int age;
    float grade;
} student_t;

// Function to sort an array of students by age
void sort_students(student_t* students, int num_students) {
    for(int i = 0; i < num_students - 1; i++) {
        for(int j = i + 1; j < num_students; j++) {
            if(students[i].age > students[j].age) {
                // Swap students[i] and students[j]
                student_t temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

// Function to print an array of students
void print_students(student_t* students, int num_students) {
    for(int i = 0; i < num_students; i++) {
        printf("Name: %s\nAge: %d\nGrade: %f\n\n", students[i].name, students[i].age, students[i].grade);
    }
}

int main() {
    // Initialize an array of students
    student_t students[5] = {
        {"Alice", 18, 85.5},
        {"Bob", 19, 90.0},
        {"Charlie", 20, 78.5},
        {"David", 21, 95.0},
        {"Eve", 22, 88.5}
    };

    // Print the unsorted array
    printf("Unsorted:\n");
    print_students(students, 5);

    // Sort the array by age
    sort_students(students, 5);

    // Print the sorted array
    printf("Sorted by age:\n");
    print_students(students, 5);

    return 0;
}