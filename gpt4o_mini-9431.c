//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 100
#define FILENAME "students.txt"

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
} Student;

// Function declarations
void add_student();
void display_students();
void save_students(Student *students, int count);
int load_students(Student *students);
void clear_screen();

int main() {
    int choice;

    do {
        clear_screen();
        printf("Student Management System\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To clear the newline character from input buffer

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                display_students();
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
        printf("Press Enter to continue...\n");
        getchar();
    } while (choice != 3);

    return 0;
}

void add_student() {
    Student new_student;
    char buffer[MAX_LINE_LENGTH];
    
    printf("Enter student name: ");
    fgets(new_student.name, MAX_NAME_LENGTH, stdin);
    strtok(new_student.name, "\n"); // Remove newline character

    printf("Enter age: ");
    fgets(buffer, MAX_LINE_LENGTH, stdin);
    new_student.age = atoi(buffer);

    printf("Enter GPA: ");
    fgets(buffer, MAX_LINE_LENGTH, stdin);
    new_student.gpa = atof(buffer);

    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    fprintf(file, "%s,%d,%.2f\n", new_student.name, new_student.age, new_student.gpa);
    fclose(file);
    printf("Student added successfully!\n");
}

void display_students() {
    Student students[100];
    int count = load_students(students);
    
    if (count == -1) {
        printf("No students found.\n");
        return;
    }

    printf("\nDisplaying Students:\n");
    printf("%-30s %-5s %-5s\n", "Name", "Age", "GPA");
    printf("---------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-5d %-5.2f\n", students[i].name, students[i].age, students[i].gpa);
    }
}

int load_students(Student *students) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        return -1; // File does not exist
    }

    char line[MAX_LINE_LENGTH];
    int count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%99[^,],%d,%f", students[count].name, &students[count].age, &students[count].gpa) == 3) {
            count++;
        }
    }

    fclose(file);
    return count;
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}