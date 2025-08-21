//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_GRADES 5

// Structure to store student information
typedef struct {
    char name[MAX_NAME_LENGTH];
    float gpa;
} student_t;

// Function to print a banner
void print_banner(void) {
    printf("==========================================================\n");
    printf("Welcome to the Grade Book System!                            \n");
    printf("==========================================================\n");
}

// Function to print the menu options
void print_menu(void) {
    printf("Please enter your selection: ");
    printf("(1) Add Student\n");
    printf("(2) View Student Records\n");
    printf("(3) Update Student Records\n");
    printf("(4) Exit\n");
}

// Function to add a student
void add_student(student_t *student) {
    printf("Enter student name: ");
    scanf("%19s", student->name);
    printf("Enter GPA: ");
    scanf("%f", &student->gpa);
    printf("Student added successfully!\n");
}

// Function to view student records
void view_student_records(student_t *students) {
    int i;
    for (i = 0; i < MAX_GRADES; i++) {
        printf("%d. %s (%.2f)\n", i + 1, students[i].name, students[i].gpa);
    }
}

// Function to update student records
void update_student_records(student_t *students, int index) {
    printf("Update student %d record: ", index + 1);
    scanf("%19s", students[index].name);
    scanf("%f", &students[index].gpa);
    printf("Student record updated successfully!\n");
}

int main(void) {
    student_t students[MAX_GRADES];
    int choice;

    // Print banner
    print_banner();

    // Print menu options
    print_menu();

    // Get user selection
    scanf("%d", &choice);

    // Process user selection
    switch (choice) {
        case 1:
            add_student(students);
            break;
        case 2:
            view_student_records(students);
            break;
        case 3:
            update_student_records(students, 0);
            break;
        case 4:
            printf("Exiting...\n");
            return 0;
    }

    return 0;
}