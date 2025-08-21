//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the number of questions and options
#define NUM_QUESTIONS 5
#define NUM_OPTIONS 4

// Define the maximum length of the answer string
#define MAX_ANSWER_LENGTH 100

// Define the maximum number of students
#define MAX_STUDENTS 10

typedef struct {
    char name[20];
    int score[NUM_QUESTIONS];
} Student;

int main() {
    // Create an array of students
    Student students[MAX_STUDENTS];
    
    // Initialize the array of students with default values
    for (int i = 0; i < MAX_STUDENTS; i++) {
        strcpy(students[i].name, "");
        for (int j = 0; j < NUM_QUESTIONS; j++) {
            students[i].score[j] = 0;
        }
    }
    
    // Prompt the user to enter the number of students
    printf("Enter the number of students: ");
    int numStudents;
    scanf("%d", &numStudents);
    
    // Prompt the user to enter the names of the students
    for (int i = 0; i < numStudents; i++) {
        printf("Enter the name of student %d: ", i + 1);
        fgets(students[i].name, sizeof(students[i].name), stdin);
    }
    
    // Prompt the user to enter the scores for each question
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        printf("Enter the score for question %d: ", i + 1);
        int score;
        scanf("%d", &score);
        for (int j = 0; j < numStudents; j++) {
            students[j].score[i] = score;
        }
    }
    
    // Calculate the total score for each student
    for (int i = 0; i < numStudents; i++) {
        int totalScore = 0;
        for (int j = 0; j < NUM_QUESTIONS; j++) {
            totalScore += students[i].score[j];
        }
        students[i].score[NUM_QUESTIONS] = totalScore;
    }
    
    // Sort the students by their total score in descending order
    for (int i = 0; i < numStudents - 1; i++) {
        for (int j = 0; j < numStudents - i - 1; j++) {
            if (students[j].score[NUM_QUESTIONS] < students[j + 1].score[NUM_QUESTIONS]) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    
    // Print the results
    printf("Results:\n");
    for (int i = 0; i < numStudents; i++) {
        printf("Student %d: %s\n", i + 1, students[i].name);
        printf("Score: %d\n", students[i].score[NUM_QUESTIONS]);
    }
    
    return 0;
}