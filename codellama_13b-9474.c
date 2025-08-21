//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: unmistakable
/*
 * Unique C Online Examination System example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent a question
typedef struct {
    char question[100];
    char answer[100];
} Question;

// Structure to represent a student
typedef struct {
    char name[50];
    int roll_no;
    int score;
    Question *questions;
    int num_questions;
} Student;

// Function to add a question to a student
void add_question(Student *student, Question *question) {
    student->questions = realloc(student->questions, (student->num_questions + 1) * sizeof(Question));
    student->questions[student->num_questions] = *question;
    student->num_questions++;
}

// Function to generate a random question
Question generate_question() {
    Question question;
    strcpy(question.question, "What is the capital of France?");
    strcpy(question.answer, "Paris");
    return question;
}

// Function to check if a student's answer is correct
int check_answer(Student *student, char *answer) {
    for (int i = 0; i < student->num_questions; i++) {
        if (strcmp(student->questions[i].answer, answer) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to display the results of a student's exam
void display_results(Student *student) {
    printf("Name: %s\n", student->name);
    printf("Roll Number: %d\n", student->roll_no);
    printf("Score: %d\n", student->score);
}

int main() {
    // Create a student
    Student student;
    strcpy(student.name, "John Doe");
    student.roll_no = 12345;
    student.score = 0;
    student.num_questions = 0;

    // Generate a random question
    Question question = generate_question();

    // Add the question to the student
    add_question(&student, &question);

    // Ask the student to answer the question
    printf("What is the capital of France?\n");
    char answer[100];
    scanf("%s", answer);

    // Check if the student's answer is correct
    int correct = check_answer(&student, answer);

    // If the answer is correct, increment the student's score
    if (correct) {
        student.score++;
    }

    // Display the results of the student's exam
    display_results(&student);

    return 0;
}