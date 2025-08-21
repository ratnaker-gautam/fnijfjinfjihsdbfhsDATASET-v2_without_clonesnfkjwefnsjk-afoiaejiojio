//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
} Student;

int main() {
    Student students[100];
    int num_students = 0;

    printf("Welcome to the Student Database!\n");

    // Create a database of students
    for (int i = 0; i < 100; i++) {
        students[i].name[0] = '\0';
        students[i].age = 0;
    }

    // Add a student
    int num_entries = 0;
    while (1) {
        printf("Enter student information:\n");
        fflush(stdout);

        printf("Name: ");
        fgets(students[num_entries].name, sizeof(students[num_entries].name), stdin);
        students[num_entries].name[strcspn(students[num_entries].name, "\n")] = '\0'; // Remove newline character

        printf("Age: ");
        scanf("%d", &students[num_entries].age);

        if (num_entries == 100) {
            printf("Database is full. Cannot add more students.\n");
            break;
        }

        printf("Add student? (y/n): ");
        fgets(students[num_entries].name, sizeof(students[num_entries].name), stdin);
        if (strcmp(students[num_entries].name, "n") == 0) {
            break;
        }

        num_students++;
        num_entries++;
    }

    // Delete a student
    while (1) {
        printf("Delete a student? (y/n): ");
        fgets(students[num_entries].name, sizeof(students[num_entries].name), stdin);
        if (strcmp(students[num_entries].name, "n") == 0) {
            break;
        }

        printf("Enter the name of the student to delete: ");
        fgets(students[num_entries].name, sizeof(students[num_entries].name), stdin);
        students[num_entries].name[strcspn(students[num_entries].name, "\n")] = '\0'; // Remove newline character

        int i = 0;
        while (i < num_students) {
            if (strcmp(students[i].name, students[num_entries].name) == 0) {
                for (int j = i; j < num_students - 1; j++) {
                    students[j] = students[j + 1];
                }

                num_students--;
                break;
            }

            i++;
        }
    }

    // Search for a student
    while (1) {
        printf("Search for a student? (y/n): ");
        fgets(students[num_entries].name, sizeof(students[num_entries].name), stdin);
        if (strcmp(students[num_entries].name, "n") == 0) {
            break;
        }

        printf("Enter the name of the student to search: ");
        fgets(students[num_entries].name, sizeof(students[num_entries].name), stdin);
        students[num_entries].name[strcspn(students[num_entries].name, "\n")] = '\0'; // Remove newline character

        int i = 0;
        while (i < num_students) {
            if (strcmp(students[i].name, students[num_entries].name) == 0) {
                printf("Name: %s\n", students[i].name);
                printf("Age: %d\n", students[i].age);
                break;
            }

            i++;
        }
    }

    printf("Goodbye!\n");

    return 0;
}