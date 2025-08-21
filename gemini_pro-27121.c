//GEMINI-pro DATASET v1.0 Category: Educational ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare a custom type to represent a student
typedef struct {
    char *name;
    int age;
    float gpa;
} Student;

// Declare a function to create a new student struct
Student *create_student(char *name, int age, float gpa) {
    Student *student = malloc(sizeof(Student));
    student->name = malloc(strlen(name) + 1);
    strcpy(student->name, name);
    student->age = age;
    student->gpa = gpa;
    return student;
}

// Declare a function to print a student struct
void print_student(Student *student) {
    printf("Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("GPA: %.2f\n", student->gpa);
}

// Declare a function to free the memory allocated for a student struct
void free_student(Student *student) {
    free(student->name);
    free(student);
}

// Declare a function to sort an array of students by their names
void sort_students_by_name(Student **students, int num_students) {
    for (int i = 0; i < num_students - 1; i++) {
        for (int j = i + 1; j < num_students; j++) {
            if (strcmp(students[i]->name, students[j]->name) > 0) {
                Student *temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

// Declare a function to find the student with the highest GPA
Student *find_student_with_highest_gpa(Student **students, int num_students) {
    Student *student_with_highest_gpa = students[0];
    for (int i = 1; i < num_students; i++) {
        if (students[i]->gpa > student_with_highest_gpa->gpa) {
            student_with_highest_gpa = students[i];
        }
    }
    return student_with_highest_gpa;
}

// Declare a function to print the names of all the students in a given age range
void print_students_in_age_range(Student **students, int num_students, int min_age, int max_age) {
    for (int i = 0; i < num_students; i++) {
        if (students[i]->age >= min_age && students[i]->age <= max_age) {
            printf("%s\n", students[i]->name);
        }
    }
}

// Declare a function to main
int main() {
    // Create an array of students
    Student *students[] = {
        create_student("Alice", 20, 3.5),
        create_student("Bob", 21, 3.8),
        create_student("Carol", 22, 3.2),
        create_student("Dave", 23, 3.7)
    };

    // Sort the students by their names
    sort_students_by_name(students, 4);

    // Print the students
    for (int i = 0; i < 4; i++) {
        print_student(students[i]);
        printf("\n");
    }

    // Find the student with the highest GPA
    Student *student_with_highest_gpa = find_student_with_highest_gpa(students, 4);

    // Print the student with the highest GPA
    printf("Student with the highest GPA:\n");
    print_student(student_with_highest_gpa);
    printf("\n");

    // Print the names of all the students in the age range 21-23
    printf("Students in the age range 21-23:\n");
    print_students_in_age_range(students, 4, 21, 23);

    // Free the memory allocated for the students
    for (int i = 0; i < 4; i++) {
        free_student(students[i]);
    }

    return 0;
}