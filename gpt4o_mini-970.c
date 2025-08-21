//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int correctAnswer;
} Question;

void displayQuestion(Question q) {
    printf("%s\n", q.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%c. %s\n", 'A' + i, q.options[i]);
    }
}

void inputAnswer(char* answer) {
    printf("Enter your answer (A/B/C/D): ");
    scanf(" %c", answer);
    *answer = toupper(*answer); // Converts to uppercase
}

int checkAnswer(char answer, int correctAnswer) {
    return (answer - 'A' == correctAnswer);
}

void runExam(Question questions[], int numQuestions) {
    int score = 0;

    for(int i = 0; i < numQuestions; i++) {
        char userAnswer;
        displayQuestion(questions[i]);
        inputAnswer(&userAnswer);

        if (checkAnswer(userAnswer, questions[i].correctAnswer)) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect! The correct answer was %c.\n\n", 'A' + questions[i].correctAnswer);
        }
    }

    printf("You have completed the exam!\n");
    printf("Your score: %d out of %d\n", score, numQuestions);
}

int main() {
    Question exam[MAX_QUESTIONS] = {
        {"What is the capital of France?", {"London", "Berlin", "Paris", "Madrid"}, 2},
        {"Which is the smallest continent?", {"Asia", "Antarctica", "Europe", "Australia"}, 1},
        {"What is the chemical symbol for water?", {"O2", "H2O", "CO2", "NaCl"}, 1},
        {"Which planet is known as the Red Planet?", {"Earth", "Venus", "Mars", "Jupiter"}, 2},
        {"Who wrote 'To Kill a Mockingbird'?", {"Harper Lee", "Mark Twain", "Ernest Hemingway", "Jane Austen"}, 0},
        {"How many bones are in the human body?", {"206", "201", "210", "220"}, 0},
        {"What is the capital city of Japan?", {"Beijing", "Seoul", "Tokyo", "Bangkok"}, 2},
        {"Which gas do plants absorb from the atmosphere?", {"Oxygen", "Carbon Dioxide", "Nitrogen", "Hydrogen"}, 1},
        {"What is the largest ocean on Earth?", {"Atlantic", "Indian", "Arctic", "Pacific"}, 3},
        {"In which year did the Titanic sink?", {"1910", "1912", "1914", "1916"}, 1}
    };

    printf("Welcome to the Online Examination System!\n");
    runExam(exam, MAX_QUESTIONS);

    return 0;
}