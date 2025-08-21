//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a question
typedef struct Question {
    char question[100];
    char options[4][50];
    int correctAnswer;
} Question;

// Function to print the question and options
void printQuestion(Question q) {
    printf("%s\n", q.question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, q.options[i]);
    }
}

// Function to get the user's answer
int getAnswer() {
    int answer;
    printf("Enter your answer (1-4): ");
    scanf("%d", &answer);
    return answer;
}

// Function to check if the answer is correct
int isCorrectAnswer(Question q, int answer) {
    return q.correctAnswer == answer;
}

// Function to get the user's score
int getScore(Question questions[], int numQuestions) {
    int score = 0;
    for (int i = 0; i < numQuestions; i++) {
        int answer = getAnswer();
        if (isCorrectAnswer(questions[i], answer)) {
            score++;
        }
    }
    return score;
}

// Main function
int main() {
    // Create an array of questions
    Question questions[] = {
        {"What is the capital of France?", {"Paris", "London", "Rome", "Berlin"}, 1},
        {"What is the largest ocean in the world?", {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean"}, 1},
        {"What is the highest mountain in the world?", {"Mount Everest", "K2", "Kangchenjunga", "Lhotse"}, 1},
        {"What is the longest river in the world?", {"Nile River", "Amazon River", "Yangtze River", "Mississippi River"}, 1},
        {"What is the largest country in the world by area?", {"Russia", "Canada", "China", "United States"}, 1}
    };

    // Get the number of questions
    int numQuestions = sizeof(questions) / sizeof(questions[0]);

    // Print the questions and get the user's answers
    for (int i = 0; i < numQuestions; i++) {
        printQuestion(questions[i]);
    }

    // Get the user's score
    int score = getScore(questions, numQuestions);

    // Print the user's score
    printf("Your score is: %d\n", score);

    return 0;
}