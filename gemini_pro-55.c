//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store student's details
typedef struct Student {
    char name[50];
    int roll_no;
    int marks;
} Student;

// Structure to store question and answer
typedef struct Question {
    char question[200];
    char options[4][50];
    int correct_answer;
} Question;

// Function to generate a random number
int generate_random_number(int n) {
    return rand() % n;
}

// Function to shuffle the order of options
void shuffle_options(char options[][50], int n) {
    for (int i = 0; i < n; i++) {
        int j = generate_random_number(n);
        char temp[50];
        strcpy(temp, options[i]);
        strcpy(options[i], options[j]);
        strcpy(options[j], temp);
    }
}

// Function to display the question and options
void display_question(Question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, question.options[i]);
    }
}

// Function to take input from the user
int get_user_input() {
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

// Function to check the answer
int check_answer(Question question, int choice) {
    return choice == question.correct_answer;
}

// Function to conduct the examination
void conduct_examination() {
    // Create an array of students
    Student students[10];

    // Create an array of questions
    Question questions[10];

    // Initialize the students and questions
    for (int i = 0; i < 10; i++) {
        strcpy(students[i].name, "Student");
        students[i].roll_no = i + 1;
        students[i].marks = 0;

        strcpy(questions[i].question, "Question");
        for (int j = 0; j < 4; j++) {
            strcpy(questions[i].options[j], "Option");
        }
        questions[i].correct_answer = 1;
    }

    // Shuffle the order of questions
    shuffle_options(questions, 10);

    // Display the welcome message
    printf("Welcome to the Online Examination System!\n");

    // Loop through each question
    for (int i = 0; i < 10; i++) {
        // Display the question and options
        display_question(questions[i]);

        // Get the user's input
        int choice = get_user_input();

        // Check the answer
        int is_correct = check_answer(questions[i], choice);

        // Update the student's marks
        if (is_correct) {
            students[i].marks++;
        }
    }

    // Display the results
    printf("Results:\n");
    for (int i = 0; i < 10; i++) {
        printf("%s (Roll No: %d) - Marks: %d\n", students[i].name, students[i].roll_no, students[i].marks);
    }
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Conduct the examination
    conduct_examination();

    return 0;
}