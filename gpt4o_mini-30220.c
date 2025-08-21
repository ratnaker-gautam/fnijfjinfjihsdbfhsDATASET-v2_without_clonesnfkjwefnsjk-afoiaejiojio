//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4

typedef struct {
    char element[20];
    char symbol[5];
    char options[MAX_OPTIONS][10];
    int answer; // index of correct option
} Question;

void initializeQuestions(Question questions[]) {
    // Initialize questions about the periodic table
    strcpy(questions[0].element, "Hydrogen");
    strcpy(questions[0].symbol, "H");
    strcpy(questions[0].options[0], "H");
    strcpy(questions[0].options[1], "O");
    strcpy(questions[0].options[2], "N");
    strcpy(questions[0].options[3], "C");
    questions[0].answer = 0;

    strcpy(questions[1].element, "Helium");
    strcpy(questions[1].symbol, "He");
    strcpy(questions[1].options[0], "He");
    strcpy(questions[1].options[1], "Li");
    strcpy(questions[1].options[2], "Be");
    strcpy(questions[1].options[3], "Ne");
    questions[1].answer = 0;

    strcpy(questions[2].element, "Lithium");
    strcpy(questions[2].symbol, "Li");
    strcpy(questions[2].options[0], "Li");
    strcpy(questions[2].options[1], "Na");
    strcpy(questions[2].options[2], "K");
    strcpy(questions[2].options[3], "Rb");
    questions[2].answer = 0;

    // More questions can be added here in a similar format
    strcpy(questions[3].element, "Carbon");
    strcpy(questions[3].symbol, "C");
    strcpy(questions[3].options[0], "C");
    strcpy(questions[3].options[1], "Si");
    strcpy(questions[3].options[2], "Ge");
    strcpy(questions[3].options[3], "Sn");
    questions[3].answer = 0;

    strcpy(questions[4].element, "Oxygen");
    strcpy(questions[4].symbol, "O");
    strcpy(questions[4].options[0], "O");
    strcpy(questions[4].options[1], "S");
    strcpy(questions[4].options[2], "F");
    strcpy(questions[4].options[3], "Cl");
    questions[4].answer = 0;
}

void shuffleQuestions(Question questions[], int num) {
    srand(time(NULL));
    for (int i = num - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

void displayQuestion(Question *q, int questionNumber) {
    printf("Question %d:\n", questionNumber + 1);
    printf("What is the symbol for %s? \n", q->element);
    
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, q->options[i]);
    }
}

int getAnswer() {
    int choice;
    printf("Enter your answer (1-%d): ", MAX_OPTIONS);
    scanf("%d", &choice);
    return choice - 1; // adjust to 0-index
}

void playQuiz(Question questions[], int numQuestions) {
    int score = 0;
    for (int i = 0; i < numQuestions; i++) {
        displayQuestion(&questions[i], i);
        int answer = getAnswer();
        if (answer == questions[i].answer) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is %s.\n\n", questions[i].options[questions[i].answer]);
        }
    }

    printf("You scored %d out of %d.\n", score, numQuestions);
}

int main() {
    Question questions[MAX_QUESTIONS];
    initializeQuestions(questions);
    shuffleQuestions(questions, MAX_QUESTIONS);
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Test your knowledge of chemical elements.\n\n");
    
    playQuiz(questions, 5); // Play with the first 5 questions

    printf("Thank you for playing!\n");
    return 0;
}