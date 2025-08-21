//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store student data
typedef struct student {
    char name[50];
    char email[50];
    int marks;
} student;

// Function to generate random questions
void generate_questions(char *questions[], int num_questions) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate num_questions random questions
    for (int i = 0; i < num_questions; i++) {
        // Allocate memory for the question
        questions[i] = malloc(100);

        // Generate a random question
        sprintf(questions[i], "Question %d: What is the capital of France?", i + 1);
    }
}

// Function to administer the exam
void administer_exam(char *questions[], int num_questions, student *students, int num_students) {
    // Start the timer
    time_t start_time = time(NULL);

    // Loop through the students
    for (int i = 0; i < num_students; i++) {
        // Loop through the questions
        for (int j = 0; j < num_questions; j++) {
            // Ask the student the question
            printf("%s\n", questions[j]);

            // Get the student's answer
            char answer[100];
            scanf("%s", answer);

            // Check if the answer is correct
            if (strcmp(answer, "Paris") == 0) {
                // Increment the student's score
                students[i].marks++;
            }
        }
    }

    // Stop the timer
    time_t end_time = time(NULL);

    // Calculate the time taken for the exam
    int time_taken = end_time - start_time;

    // Print the results
    printf("Results:\n");
    for (int i = 0; i < num_students; i++) {
        printf("%s: %d marks (%d seconds)\n", students[i].name, students[i].marks, time_taken);
    }
}

// Main function
int main() {
    // Generate the questions
    char *questions[10];
    generate_questions(questions, 10);

    // Create the students
    student students[5];
    strcpy(students[0].name, "Alice");
    strcpy(students[0].email, "alice@example.com");
    students[0].marks = 0;

    strcpy(students[1].name, "Bob");
    strcpy(students[1].email, "bob@example.com");
    students[1].marks = 0;

    strcpy(students[2].name, "Carol");
    strcpy(students[2].email, "carol@example.com");
    students[2].marks = 0;

    strcpy(students[3].name, "Dave");
    strcpy(students[3].email, "dave@example.com");
    students[3].marks = 0;

    strcpy(students[4].name, "Eve");
    strcpy(students[4].email, "eve@example.com");
    students[4].marks = 0;

    // Administer the exam
    administer_exam(questions, 10, students, 5);

    // Free the memory allocated for the questions
    for (int i = 0; i < 10; i++) {
        free(questions[i]);
    }

    return 0;
}