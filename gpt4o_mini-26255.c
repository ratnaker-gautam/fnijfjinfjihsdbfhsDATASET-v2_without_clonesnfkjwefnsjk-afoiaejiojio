//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int age;
    float grades[5]; // Assume each student has 5 grades
    float average;
} Student;

void calculate_average(Student *student) {
    float sum = 0.0f;
    for (int i = 0; i < 5; i++) {
        sum += student->grades[i];
    }
    student->average = sum / 5.0f;
}

void input_student(Student *student) {
    printf("Enter student's name: ");
    fgets(student->name, NAME_LENGTH, stdin);
    student->name[strcspn(student->name, "\n")] = 0;  // Remove newline character

    printf("Enter age: ");
    scanf("%d", &student->age);

    printf("Enter 5 grades: ");
    for (int i = 0; i < 5; i++) {
        scanf("%f", &student->grades[i]);
    }

    calculate_average(student);
}

void display_student(const Student *student) {
    printf("\nStudent Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("Grades: ");
    for (int i = 0; i < 5; i++) {
        printf("%.2f ", student->grades[i]);
    }
    printf("\nAverage Grade: %.2f\n", student->average);
}

void save_students_to_file(const Student students[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d,", students[i].name, students[i].age);
        for (int j = 0; j < 5; j++) {
            fprintf(file, "%.2f", students[i].grades[j]);
            if (j < 4) fprintf(file, ",");
        }
        fprintf(file, ",%.2f\n", students[i].average);
    }

    fclose(file);
}

void load_students_from_file(Student students[], int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (*count < MAX_STUDENTS && fscanf(file, "%49[^,],%d,", students[*count].name, &students[*count].age) == 2) {
        for (int i = 0; i < 5; i++) {
            fscanf(file, "%f,", &students[*count].grades[i]);
        }
        fscanf(file, "%f\n", &students[*count].average);
        (*count)++;
    }

    fclose(file);
}

int main() {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    while (1) {
        printf("\n--- Student Management System ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Save Students to File\n");
        printf("4. Load Students from File\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character left in the input buffer

        switch (choice) {
            case 1: // Add Student
                if (count < MAX_STUDENTS) {
                    input_student(&students[count]);
                    count++;
                } else {
                    printf("Maximum student limit reached!\n");
                }
                break;
            case 2: // Display Students
                if (count == 0) {
                    printf("No students to display.\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        display_student(&students[i]);
                    }
                }
                break;
            case 3: // Save to file
                save_students_to_file(students, count, "students.txt");
                printf("Students saved to students.txt\n");
                break;
            case 4: // Load from file
                load_students_from_file(students, &count, "students.txt");
                printf("Students loaded from students.txt\n");
                break;
            case 5: // Exit
                printf("Exiting program.\n");
                exit(EXIT_SUCCESS);
            default: // Invalid choice
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}