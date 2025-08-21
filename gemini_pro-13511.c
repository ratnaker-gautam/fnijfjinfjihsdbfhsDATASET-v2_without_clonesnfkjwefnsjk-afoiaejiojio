//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of questions and choices
#define MAX_QUESTIONS 10
#define MAX_CHOICES 5

// Define the question structure
typedef struct {
    char question[100];
    char choices[MAX_CHOICES][100];
    int correct_answer;
} Question;

// Declare the array of questions
Question questions[MAX_QUESTIONS];

// Generate random questions and choices
void generate_questions() {
    srand(time(NULL));
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        // Generate the question
        sprintf(questions[i].question, "Question %d: What is the capital of country %d?", i + 1, rand() % 195 + 1);

        // Generate the choices
        for (int j = 0; j < MAX_CHOICES; j++) {
            // Generate a random capital city
            char capital[100];
            sprintf(capital, "Capital %d", rand() % 1000 + 1);

            // Set the correct answer to be the first choice
            if (j == 0) {
                questions[i].correct_answer = 1;
                strcpy(questions[i].choices[j], capital);
            } else {
                strcpy(questions[i].choices[j], capital);
            }
        }
    }
}

// Print the questions and choices
void print_questions() {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < MAX_CHOICES; j++) {
            printf("Choice %d: %s\n", j + 1, questions[i].choices[j]);
        }
    }
}

// Get the user's answers
void get_answers(int answers[]) {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        int answer;
        printf("Enter your answer for question %d: ", i + 1);
        scanf("%d", &answer);
        answers[i] = answer;
    }
}

// Check the user's answers
int check_answers(int answers[]) {
    int score = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        if (answers[i] == questions[i].correct_answer) {
            score++;
        }
    }
    return score;
}

// Print the score
void print_score(int score) {
    printf("Your score is %d out of %d.\n", score, MAX_QUESTIONS);
}

// Main function
int main() {
    // Generate the questions and choices
    generate_questions();

    // Print the questions and choices
    print_questions();

    // Get the user's answers
    int answers[MAX_QUESTIONS];
    get_answers(answers);

    // Check the user's answers
    int score = check_answers(answers);

    // Print the score
    print_score(score);

    return 0;
}