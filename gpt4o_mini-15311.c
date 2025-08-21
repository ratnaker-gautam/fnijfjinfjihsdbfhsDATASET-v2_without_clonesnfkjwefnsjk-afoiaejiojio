//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTIONS 10

typedef struct {
    char name[30];
    char symbol[3];
    int atomicNumber;
} Element;

typedef struct {
    char question[100];
    char answer[30];
} QuizQuestion;

Element elements[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1}, {"Helium", "He", 2}, {"Lithium", "Li", 3}, 
    {"Beryllium", "Be", 4}, {"Boron", "B", 5}, {"Carbon", "C", 6}, 
    {"Nitrogen", "N", 7}, {"Oxygen", "O", 8}, {"Fluorine", "F", 9}, 
    {"Neon", "Ne", 10}, // ... Add more elements here
    {"Copernicium", "Cn", 112}, {"Nihonium", "Nh", 113}, {"Flerovium", "Fl", 114}, 
    {"Moscovium", "Mc", 115}, {"Livermorium", "Lv", 116}, {"Tennessine", "Ts", 117}, 
    {"Oganesson", "Og", 118}
};

QuizQuestion quizQuestions[MAX_QUESTIONS];

void initializeQuizQuestions() {
    strcpy(quizQuestions[0].question, "What is the symbol for Hydrogen?");
    strcpy(quizQuestions[0].answer, "H");

    strcpy(quizQuestions[1].question, "What is the atomic number of Helium?");
    strcpy(quizQuestions[1].answer, "2");

    strcpy(quizQuestions[2].question, "What is the symbol for Oxygen?");
    strcpy(quizQuestions[2].answer, "O");

    strcpy(quizQuestions[3].question, "What is the atomic number of Carbon?");
    strcpy(quizQuestions[3].answer, "6");

    strcpy(quizQuestions[4].question, "What is the symbol for Nitrogen?");
    strcpy(quizQuestions[4].answer, "N");

    // Add more questions as needed
}

void askQuiz() {
    int correctAnswers = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        char userAnswer[30];
        printf("%s\n", quizQuestions[i].question);
        printf("Your answer: ");
        fgets(userAnswer, sizeof(userAnswer), stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline character

        if (strcmp(userAnswer, quizQuestions[i].answer) == 0) {
            printf("Correct!\n\n");
            correctAnswers++;
        } else {
            printf("Incorrect! The correct answer is %s.\n\n", quizQuestions[i].answer);
        }
    }
    printf("You got %d out of %d questions correct!\n", correctAnswers, MAX_QUESTIONS);
}

void startQuiz() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Answer the following questions:\n");
    askQuiz();
}

void printInstructions() {
    printf("Instructions:\n");
    printf("1. Read the question and type your answer.\n");
    printf("2. Hit enter to submit your answer.\n");
    printf("3. Your score will be displayed at the end.\n");
}

int main() {
    srand(time(NULL));
    initializeQuizQuestions();
    printInstructions();
    startQuiz();
    return 0;
}