//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store student's details
typedef struct student {
    char name[50];
    int roll_no;
    int marks[5];
    float average;
} student;

// Structure to store the questions and answers
typedef struct question {
    char question[200];
    char options[4][50];
    char correct_answer;
} question;

// Function to initialize the student's details
void initialize_student(student *s, char *name, int roll_no) {
    strcpy(s->name, name);
    s->roll_no = roll_no;
    for (int i = 0; i < 5; i++) {
        s->marks[i] = -1;
    }
    s->average = -1;
}

// Function to initialize the questions and answers
void initialize_question(question *q, char *question, char *options, char correct_answer) {
    strcpy(q->question, question);
    for (int i = 0; i < 4; i++) {
        strcpy(q->options[i], options[i]);
    }
    q->correct_answer = correct_answer;
}

// Function to display the student's details
void display_student(student s) {
    printf("Name: %s\n", s.name);
    printf("Roll No: %d\n", s.roll_no);
    printf("Marks:\n");
    for (int i = 0; i < 5; i++) {
        printf("Subject %d: %d\n", i + 1, s.marks[i]);
    }
    printf("Average: %.2f\n", s.average);
}

// Function to display the questions and answers
void display_question(question q) {
    printf("%s\n", q.question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, q.options[i]);
    }
}

// Function to check if the answer is correct
int is_correct_answer(question q, char answer) {
    return q.correct_answer == answer;
}

// Function to calculate the average of the marks
float calculate_average(student s) {
    float sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += s.marks[i];
    }
    return sum / 5;
}

// Function to conduct the online examination
void conduct_examination() {
    // Initialize the students and questions
    student students[3];
    question questions[5];
    initialize_student(&students[0], "John Doe", 1);
    initialize_student(&students[1], "Jane Doe", 2);
    initialize_student(&students[2], "John Smith", 3);
    initialize_question(&questions[0], "What is the capital of India?", "New Delhi,Mumbai,Kolkata,Chennai", 'A');
    initialize_question(&questions[1], "Who is the Prime Minister of India?", "Narendra Modi,Rahul Gandhi,Sonia Gandhi,Manmohan Singh", 'A');
    initialize_question(&questions[2], "What is the currency of India?", "Rupee,Dollar,Euro,Pound", 'A');
    initialize_question(&questions[3], "What is the national animal of India?", "Tiger,Lion,Elephant,Leopard", 'A');
    initialize_question(&questions[4], "Who is the President of India?", "Ram Nath Kovind,Pranab Mukherjee,Pratibha Patil,A. P. J. Abdul Kalam", 'A');

    // Display the instructions to the students
    printf("Welcome to the online examination!\n");
    printf("You will be given 5 questions.\n");
    printf("Each question has 4 options.\n");
    printf("Choose the correct answer by entering the letter corresponding to the option.\n");
    printf("You have 10 minutes to complete the examination.\n");
    printf("Good luck!\n");

    // Start the timer
    time_t start_time = time(NULL);

    // Loop through the questions and display them to the students
    for (int i = 0; i < 5; i++) {
        display_question(questions[i]);

        // Get the answer from the student
        char answer;
        printf("Enter your answer: ");
        scanf(" %c", &answer);

        // Check if the answer is correct
        if (is_correct_answer(questions[i], answer)) {
            // Increment the student's marks
            students[i].marks[i] = 1;
        }
    }

    // Stop the timer
    time_t end_time = time(NULL);

    // Calculate the time taken by the student
    int time_taken = end_time - start_time;

    // Calculate the average of the marks for each student
    for (int i = 0; i < 3; i++) {
        students[i].average = calculate_average(students[i]);
    }

    // Display the results to the students
    printf("Results:\n");
    for (int i = 0; i < 3; i++) {
        display_student(students[i]);
    }

    // Display the time taken by the students
    printf("Time taken: %d seconds\n", time_taken);
}

// Main function
int main() {
    conduct_examination();
    return 0;
}