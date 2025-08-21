//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_PROBLEMS 10
#define MAX_QUESTION_LENGTH 50

typedef struct {
    char question[MAX_QUESTION_LENGTH];
    int answer;
} MathProblem;

void generateProblems(MathProblem problems[], int count) {
    for (int i = 0; i < count; i++) {
        int num1 = rand() % 100;
        int num2 = rand() % 100;
        char operator = (rand() % 2) == 0 ? '+' : '-';
        
        if (operator == '+') {
            problems[i].answer = num1 + num2;
        } else {
            problems[i].answer = num1 - num2;
        }
        
        snprintf(problems[i].question, MAX_QUESTION_LENGTH, "%d %c %d = ?", num1, operator, num2);
    }
}

int main() {
    srand(time(NULL));  // Seed for randomness
    
    MathProblem problems[NUM_PROBLEMS];
    generateProblems(problems, NUM_PROBLEMS);
    
    char userInput[MAX_QUESTION_LENGTH];
    int score = 0;
    
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will solve %d mathematical problems. Type the answer and press enter:\n\n", NUM_PROBLEMS);
    
    clock_t start = clock();  // Timer starts

    for (int i = 0; i < NUM_PROBLEMS; i++) {
        printf("%s ", problems[i].question);
        
        fgets(userInput, MAX_QUESTION_LENGTH, stdin);
        userInput[strcspn(userInput, "\n")] = 0;  // Remove newline character

        if (strcmp(userInput, "exit") == 0) {
            printf("Exiting the test. Your score: %d\n", score);
            return 0;
        }

        if (atoi(userInput) == problems[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer was: %d\n", problems[i].answer);
        }
    }

    clock_t end = clock();  // Timer stops
    double timeTaken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nTest complete! Your score: %d/%d\n", score, NUM_PROBLEMS);
    printf("Total time taken: %.2f seconds\n", timeTaken);
    
    double speed = (double)score / timeTaken * 60;  // Answers per minute
    printf("Your typing speed: %.2f answers/minute\n", speed);
    
    return 0;
}