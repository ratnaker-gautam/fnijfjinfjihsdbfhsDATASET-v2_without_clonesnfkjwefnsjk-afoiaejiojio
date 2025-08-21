//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_LENGTH 100

// Struct to hold question details
typedef struct {
    char question[MAX_LENGTH];
    char answer[MAX_LENGTH];
} QuizQuestion;

// Function declarations
void initializeQuestions(QuizQuestion questions[]);
void askQuestions(const QuizQuestion questions[]);
int calculateScore(const QuizQuestion questions[], int answers[]);
void printResults(int score);

int main() {
    printf("Welcome to the Quiz Game!\n");
    
    // Array to hold quiz questions
    QuizQuestion questions[MAX_QUESTIONS];

    // Initialize questions
    initializeQuestions(questions);

    // Array to hold answers (1 for correct, 0 for incorrect)
    int answers[MAX_QUESTIONS] = {0};

    // Ask questions and store responses
    askQuestions(questions);
    
    // Calculate score
    int score = calculateScore(questions, answers);

    // Print results
    printResults(score);

    return 0;
}

void initializeQuestions(QuizQuestion questions[]) {
    // Question 1
    strcpy(questions[0].question, "What is the capital of France? ");
    strcpy(questions[0].answer, "Paris");

    // Question 2
    strcpy(questions[1].question, "What is 2 + 2? ");
    strcpy(questions[1].answer, "4");

    // Question 3
    strcpy(questions[2].question, "What programming language is this? ");
    strcpy(questions[2].answer, "C");

    // Question 4
    strcpy(questions[3].question, "What is the color of the sky on a clear day? ");
    strcpy(questions[3].answer, "Blue");

    // Question 5
    strcpy(questions[4].question, "What is the largest planet in our solar system? ");
    strcpy(questions[4].answer, "Jupiter");
}

void askQuestions(const QuizQuestion questions[]) {
    char userAnswer[MAX_LENGTH];
    
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%d. %s", i + 1, questions[i].question);
        printf("Your answer: ");
        
        // Get user input
        fgets(userAnswer, sizeof(userAnswer), stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline character

        // Check if the answer matches
        if (strcasecmp(userAnswer, questions[i].answer) == 0) {
            printf("Correct!\n");
        } else {
            printf("Sorry, that's incorrect. The correct answer was: %s\n", questions[i].answer);
        }
    }
}

int calculateScore(const QuizQuestion questions[], int answers[]) {
    int score = 0;
    char userAnswer[MAX_LENGTH];

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%d. %s", i + 1, questions[i].question);
        printf("Your answer: ");
        
        fgets(userAnswer, sizeof(userAnswer), stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline character

        // Check if answer is correct
        if (strcasecmp(userAnswer, questions[i].answer) == 0) {
            answers[i] = 1; // Correct answer
            score++;
        } else {
            answers[i] = 0; // Incorrect answer
        }
    }
    return score;
}

void printResults(int score) {
    printf("\nYour total score is: %d out of %d\n", score, MAX_QUESTIONS);
    
    if (score == MAX_QUESTIONS) {
        printf("Congratulations! You got a perfect score!\n");
    } else if (score >= 3) {
        printf("Well done! You scored well!\n");
    } else {
        printf("Keep trying! Practice makes perfect.\n");
    }
}