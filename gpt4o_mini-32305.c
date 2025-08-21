//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: retro
#include <stdio.h>

/* Retro Bitwise Operations Example */
#define MAX_STUDENTS 8

typedef struct {
    char name[20];
    unsigned int scores; // using bits to represent passed/failed subjects
} Student;

void displayScores(unsigned int scores) {
    printf("Subjects (1: Passed, 0: Failed): ");
    for (int i = 0; i < 8; i++) {
        if (scores & (1 << i)) {
            printf("1 ");
        } else {
            printf("0 ");
        }
    }
    printf("\n");
}

void setScore(Student *student, int subjectIndex, int status) {
    if (status) {
        student->scores |= (1 << subjectIndex); // Set the bit to 1 (Passed)
    } else {
        student->scores &= ~(1 << subjectIndex); // Set the bit to 0 (Failed)
    }
}

void toggleScore(Student *student, int subjectIndex) {
    student->scores ^= (1 << subjectIndex); // Toggle the bit
}

void displayStudentInfo(Student student) {
    printf("Student Name: %s\n", student.name);
    displayScores(student.scores);
}

void displayAllStudents(Student students[], int count) {
    printf("\n--- Students Scores ---\n");
    for (int i = 0; i < count; i++) {
        displayStudentInfo(students[i]);
    }
}

int allPassed(unsigned int scores) {
    return scores == 0xFF; // All bits are set (All subjects passed)
}

int anyPassed(unsigned int scores) {
    return scores != 0; // Any bit set means at least one subject passed
}

int main() {
    printf("Welcome to Retro Bitwise Operations Example!\n");

    Student students[MAX_STUDENTS] = {
        {"Alice", 0},
        {"Bob", 0},
        {"Charlie", 0},
        {"David", 0},
        {"Eva", 0},
        {"Frank", 0},
        {"Grace", 0},
        {"Hank", 0}
    };

    // Set scores for each student (0 = Failed, 1 = Passed)
    setScore(&students[0], 0, 1); // Alice passed subject 0
    setScore(&students[0], 1, 1); // Alice passed subject 1
    setScore(&students[1], 2, 1); // Bob passed subject 2
    setScore(&students[2], 3, 0); // Charlie failed subject 3
    setScore(&students[2], 4, 1); // Charlie passed subject 4
    setScore(&students[3], 5, 1); // David passed subject 5
    setScore(&students[4], 6, 0); // Eva failed subject 6
    setScore(&students[5], 7, 1); // Frank passed subject 7
    setScore(&students[6], 0, 1); // Grace passed subject 0
    setScore(&students[7], 1, 0); // Hank failed subject 1

    displayAllStudents(students, MAX_STUDENTS);

    // Checking if any student has passed all subjects
    printf("\nChecking if any student passed all subjects:\n");
    for (int i = 0; i < MAX_STUDENTS; i++) {
        if (allPassed(students[i].scores)) {
            printf("%s has passed all subjects!\n", students[i].name);
        } else if (anyPassed(students[i].scores)) {
            printf("%s has not passed all subjects.\n", students[i].name);
        } else {
            printf("%s failed all subjects.\n", students[i].name);
        }
    }

    // Toggle some scores for demonstration
    printf("\nToggling scores for demonstration:\n");
    toggleScore(&students[1], 2); // Let's change Bob's status for subject 2.

    displayAllStudents(students, MAX_STUDENTS);

    printf("\nGoodbye from the Retro Bitwise Operations Example!\n");
    return 0;
}