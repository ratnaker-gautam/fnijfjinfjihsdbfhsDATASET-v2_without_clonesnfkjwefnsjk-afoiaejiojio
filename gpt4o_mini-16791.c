//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to hold a student's information
typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

// Function prototypes
void displayMenu();
void addStudent(Student *students, int *count);
void displayStudents(Student *students, int count);
void sortStudents(Student *students, int count);
void saveToFile(Student *students, int count);
void loadFromFile(Student *students, int *count);

int main() {
    Student students[100]; // Array to hold up to 100 students
    int count = 0;         // Current student count
    loadFromFile(students, &count); // Load existing students from file

    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                displayStudents(students, count);
                break;
            case 3:
                sortStudents(students, count);
                break;
            case 4:
                saveToFile(students, count);
                break;
            case 0:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

// Function to display the main menu
void displayMenu() {
    printf("\n--- Student Management System ---\n");
    printf("1. Add Student\n");
    printf("2. Display Students\n");
    printf("3. Sort Students by Grade\n");
    printf("4. Save Students to File\n");
    printf("0. Exit\n");
}

// Function to add a student
void addStudent(Student *students, int *count) {
    if (*count >= 100) {
        printf("Cannot add more than 100 students.\n");
        return;
    }
    
    Student newStudent;
    
    printf("Enter name: ");
    scanf(" %[^\n]", newStudent.name);  // Read string with spaces
    printf("Enter age: ");
    scanf("%d", &newStudent.age);
    printf("Enter grade: ");
    scanf("%f", &newStudent.grade);
    
    students[*count] = newStudent;
    (*count)++;
    printf("Student added successfully!\n");
}

// Function to display students
void displayStudents(Student *students, int count) {
    if (count == 0) {
        printf("No students to display.\n");
        return;
    }
    
    printf("\n--- List of Students ---\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Age: %d, Grade: %.2f\n", students[i].name, students[i].age, students[i].grade);
    }
}

// Function to sort students by grade (Bubble Sort for simplicity)
void sortStudents(Student *students, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].grade > students[j + 1].grade) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    printf("Students sorted by grade!\n");
}

// Function to save students to a file
void saveToFile(Student *students, int count) {
    FILE *file = fopen("students.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %d %.2f\n", students[i].name, students[i].age, students[i].grade);
    }
    fclose(file);
    printf("Students saved to file successfully!\n");
}

// Function to load students from a file
void loadFromFile(Student *students, int *count) {
    FILE *file = fopen("students.txt", "r");
    if (file == NULL) {
        printf("No previous records found. Starting fresh.\n");
        return;
    }
    
    while (fscanf(file, "%49s %d %f", students[*count].name, &students[*count].age, &students[*count].grade) == 3) {
        (*count)++;
    }
    
    fclose(file);
    printf("%d students loaded from file.\n", *count);
}