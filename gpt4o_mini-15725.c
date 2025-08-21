//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define NAME_LENGTH 50

struct Question {
    char questionText[256];
    char options[4][100];
    int correctOption;
};

void displayQuestion(struct Question q, int questionNumber) {
    printf("Question %d: %s\n", questionNumber + 1, q.questionText);
    for (int i = 0; i < 4; i++) {
        printf("Option %d: %s\n", i + 1, q.options[i]);
    }
}

int administerExam(struct Question questions[], int totalQuestions) {
    int score = 0;
    int userAnswer;
    
    for (int i = 0; i < totalQuestions; i++) {
        displayQuestion(questions[i], i);
        printf("Enter your answer (1-4): ");
        scanf("%d", &userAnswer); // Read user answer
        
        if (userAnswer - 1 == questions[i].correctOption) {
            score++;
            printf("Correct!\n\n");
        } else {
            printf("Wrong! The correct answer was Option %d.\n\n", questions[i].correctOption + 1);
        }
    }

    return score;
}

void displayResult(char* name, int score, int totalQuestions) {
    printf("Congratulations, %s!\n", name);
    printf("You scored %d out of %d!\n", score, totalQuestions);
}

int main() {
    struct Question questions[MAX_QUESTIONS] = {
        {"What is the capital of France?", {"Berlin", "Madrid", "Paris", "Lisbon"}, 2},
        {"2 + 2 equals?", {"3", "4", "5", "6"}, 1},
        {"What is the first month of the year?", {"January", "February", "March", "April"}, 0},
        {"Which planet is known as the Red Planet?", {"Earth", "Mars", "Jupiter", "Saturn"}, 1},
        {"What is the largest mammal in the world?", {"Elephant", "Blue Whale", "Shark", "Giraffe"}, 1},
        {"What is the boiling point of water?", {"50°C", "100°C", "0°C", "200°C"}, 1},
        {"What is the chemical symbol for gold?", {"Au", "Ag", "Pb", "Fe"}, 0},
        {"Which element has the atomic number 1?", {"Oxygen", "Helium", "Hydrogen", "Carbon"}, 2},
        {"What is the square root of 16?", {"2", "3", "4", "5"}, 2},
        {"Which ocean is the largest?", {"Atlantic", "Indian", "Arctic", "Pacific"}, 3}
    };

    char name[NAME_LENGTH];
    printf("Welcome to the Online Examination System\n");
    printf("Please enter your name: ");
    scanf("%s", name); // Read user's name

    printf("\nHello, %s! You are about to take a quiz.\n", name);
    printf("Please answer the following questions:\n\n");

    int score = administerExam(questions, MAX_QUESTIONS);
    
    displayResult(name, score, MAX_QUESTIONS);
    
    return 0;
}