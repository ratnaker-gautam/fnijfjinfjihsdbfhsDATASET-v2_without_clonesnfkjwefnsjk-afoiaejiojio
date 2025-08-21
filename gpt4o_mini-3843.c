//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_STRING_LENGTH 50

// Structure to hold a student's information
typedef struct {
    int id;
    char name[MAX_STRING_LENGTH];
} Student;

// Function to generate a random ID and name
void generateStudentData(Student *students, int count) {
    char names[][MAX_STRING_LENGTH] = {
        "Alice", "Bob", "Charlie", "David", "Eva", 
        "Fiona", "George", "Hannah", "Ian", "Jack",
        "Karen", "Leo", "Mia", "Nina", "Oscar",
        "Paul", "Quinn", "Rita", "Sam", "Tina",
        "Uma", "Vera", "Will", "Xena", "Yara", "Zach"
    };

    for (int i = 0; i < count; i++) {
        students[i].id = rand() % 1000; // Random ID between 0 and 999
        strcpy(students[i].name, names[rand() % (sizeof(names) / sizeof(names[0]))]);
    }
}

// Function to perform linear search on the student array
int linearSearch(Student *students, int size, int id) {
    for (int i = 0; i < size; i++) {
        if (students[i].id == id) {
            return i; // Return index if found
        }
    }
    return -1; // Return -1 if not found
}

// Function to display the student details
void displayStudent(const Student *student) {
    if (student != NULL) {
        printf("Student ID: %d, Name: %s\n", student->id, student->name);
    } else {
        printf("Student not found!\n");
    }
}

// Function to display the student array
void displayAllStudents(const Student *students, int size) {
    printf("\nList of Students:\n");
    for (int i = 0; i < size; i++) {
        printf("ID: %d, Name: %s\n", students[i].id, students[i].name);
    }
}

int main() {
    srand(time(0)); // Seed the random number generator

    Student students[MAX_SIZE];
    int totalStudents = 20; // Let's say we have 20 students
    generateStudentData(students, totalStudents);

    // Display all students
    displayAllStudents(students, totalStudents);

    int searchID;
    printf("\nEnter the Student ID to search for: ");
    scanf("%d", &searchID);

    int index = linearSearch(students, totalStudents, searchID);
    displayStudent(index != -1 ? &students[index] : NULL);

    return 0;
}