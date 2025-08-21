//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LENGTH 50
#define MAX_STUDENTS 100

typedef struct {
    char name[NAME_LENGTH];
    int age;
    float gpa;
} Student;

void allocateStudentArray(Student **students, int size) {
    *students = (Student *)malloc(size * sizeof(Student));
    if (*students == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
}

void freeStudentArray(Student *students) {
    free(students);
}

void addStudent(Student *students, int index, const char *name, int age, float gpa) {
    strncpy(students[index].name, name, NAME_LENGTH);
    students[index].age = age;
    students[index].gpa = gpa;
}

void printStudent(const Student *student) {
    printf("Name: %s, Age: %d, GPA: %.2f\n", student->name, student->age, student->gpa);
}

void printStudents(const Student *students, int size) {
    for (int i = 0; i < size; i++) {
        printStudent(&students[i]);
    }
}

void sortStudentsByGPA(Student *students, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                // Swap students
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

void saveStudentsToFile(const Student *students, int size, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for writing: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < size; i++) {
        fprintf(file, "%s,%d,%.2f\n", students[i].name, students[i].age, students[i].gpa);
    }
    fclose(file);
}

void loadStudentsFromFile(Student *students, int *size, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for reading: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    char buffer[100];
    *size = 0;
    
    while (fgets(buffer, sizeof(buffer), file) && *size < MAX_STUDENTS) {
        char name[NAME_LENGTH];
        int age;
        float gpa;
        
        sscanf(buffer, "%[^,],%d,%f", name, &age, &gpa);
        addStudent(students, *size, name, age, gpa);
        (*size)++;
    }
    fclose(file);
}

int main() {
    Student *students = NULL;
    int student_count = 0;
    
    allocateStudentArray(&students, MAX_STUDENTS);
    
    // Adding sample students
    addStudent(students, student_count++, "Alice", 20, 3.8);
    addStudent(students, student_count++, "Bob", 22, 3.6);
    addStudent(students, student_count++, "Charlie", 19, 3.9);
    
    printf("Students before sorting:\n");
    printStudents(students, student_count);
    
    // Sort students by GPA
    sortStudentsByGPA(students, student_count);
    
    printf("\nStudents after sorting by GPA:\n");
    printStudents(students, student_count);
    
    // Save to file
    saveStudentsToFile(students, student_count, "students.txt");
    
    // Clear current student array
    student_count = 0;
    
    // Load from file
    loadStudentsFromFile(students, &student_count, "students.txt");
    
    printf("\nStudents loaded from file:\n");
    printStudents(students, student_count);
    
    // Clean up memory
    freeStudentArray(students);
    
    return EXIT_SUCCESS;
}