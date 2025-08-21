//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 4
#define MAX_QUESTIONS 3
#define BUFFER_SIZE 50

typedef struct {
    char name[BUFFER_SIZE];
    char symbol[3];
    char questions[MAX_QUESTIONS][BUFFER_SIZE];
    char options[MAX_QUESTIONS][4][BUFFER_SIZE];
    int correct_answer[MAX_QUESTIONS];
} Element;

void initialize_elements(Element elements[]) {
    // Initialize a few elements with questions
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    strcpy(elements[0].questions[0], "What is the atomic number of Hydrogen?");
    strcpy(elements[0].options[0][0], "1");
    strcpy(elements[0].options[0][1], "2");
    strcpy(elements[0].options[0][2], "3");
    strcpy(elements[0].options[0][3], "0");
    elements[0].correct_answer[0] = 0;

    strcpy(elements[0].questions[1], "Is Hydrogen a metal?");
    strcpy(elements[0].options[1][0], "Yes");
    strcpy(elements[0].options[1][1], "No");
    strcpy(elements[0].options[1][2], "Maybe");
    strcpy(elements[0].options[1][3], "Not sure");
    elements[0].correct_answer[1] = 1;

    strcpy(elements[0].questions[2], "What is the molecular form of Hydrogen?");
    strcpy(elements[0].options[2][0], "H2");
    strcpy(elements[0].options[2][1], "H");
    strcpy(elements[0].options[2][2], "H3");
    strcpy(elements[0].options[2][3], "H4");
    elements[0].correct_answer[2] = 0;

    // Initialize other elements similarly
    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    strcpy(elements[1].questions[0], "What is the atomic number of Helium?");
    strcpy(elements[1].options[0][0], "1");
    strcpy(elements[1].options[0][1], "2");
    strcpy(elements[1].options[0][2], "3");
    strcpy(elements[1].options[0][3], "4");
    elements[1].correct_answer[0] = 1;

    strcpy(elements[1].questions[1], "Is Helium a noble gas?");
    strcpy(elements[1].options[1][0], "Yes");
    strcpy(elements[1].options[1][1], "No");
    strcpy(elements[1].options[1][2], "Depends");
    strcpy(elements[1].options[1][3], "Not sure");
    elements[1].correct_answer[1] = 0;

    strcpy(elements[1].questions[2], "What is the molecular form of Helium?");
    strcpy(elements[1].options[2][0], "He2");
    strcpy(elements[1].options[2][1], "He");
    strcpy(elements[1].options[2][2], "He3");
    strcpy(elements[1].options[2][3], "He4");
    elements[1].correct_answer[2] = 1;

    // Add more elements as desired
    strcpy(elements[2].name, "Oxygen");
    strcpy(elements[2].symbol, "O");

    // Initialize questions and options for Oxygen
    strcpy(elements[2].questions[0], "What is the atomic number of Oxygen?");
    strcpy(elements[2].options[0][0], "6");
    strcpy(elements[2].options[0][1], "8");
    strcpy(elements[2].options[0][2], "16");
    strcpy(elements[2].options[0][3], "18");
    elements[2].correct_answer[0] = 1;

    strcpy(elements[2].questions[1], "Is Oxygen essential for human life?");
    strcpy(elements[2].options[1][0], "Yes");
    strcpy(elements[2].options[1][1], "No");
    strcpy(elements[2].options[1][2], "Only sometimes");
    strcpy(elements[2].options[1][3], "Not sure");
    elements[2].correct_answer[1] = 0;

    strcpy(elements[2].questions[2], "What is the molecular form of Oxygen in air?");
    strcpy(elements[2].options[2][0], "O2");
    strcpy(elements[2].options[2][1], "O3");
    strcpy(elements[2].options[2][2], "O4");
    strcpy(elements[2].options[2][3], "O");
    elements[2].correct_answer[2] = 0;

    strcpy(elements[3].name, "Carbon");
    strcpy(elements[3].symbol, "C");

    strcpy(elements[3].questions[0], "What is the atomic number of Carbon?");
    strcpy(elements[3].options[0][0], "6");
    strcpy(elements[3].options[0][1], "12");
    strcpy(elements[3].options[0][2], "8");
    strcpy(elements[3].options[0][3], "4");
    elements[3].correct_answer[0] = 0;

    strcpy(elements[3].questions[1], "Is Carbon a non-metal?");
    strcpy(elements[3].options[1][0], "Yes");
    strcpy(elements[3].options[1][1], "No");
    strcpy(elements[3].options[1][2], "Depends on the situation");
    strcpy(elements[3].options[1][3], "Not sure");
    elements[3].correct_answer[1] = 0;

    strcpy(elements[3].questions[2], "What is the molecular form of Carbon Dioxide?");
    strcpy(elements[3].options[2][0], "CO2");
    strcpy(elements[3].options[2][1], "C2O");
    strcpy(elements[3].options[2][2], "CO");
    strcpy(elements[3].options[2][3], "C3O2");
    elements[3].correct_answer[2] = 0;
}

void display_welcome_message() {
    printf("\033[1;32m"); // Green text
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Let's see how well you know your elements!\n");
    printf("\033[0m"); // Reset text color
}

void display_element_quiz(Element element) {
    int i, answer;
    
    printf("\nQuiz for Element: \033[1;34m%s (%s)\033[0m\n", element.name, element.symbol);
    
    for (i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", element.questions[i]);
        for (int j = 0; j < 4; j++) {
            printf("  %d) %s\n", j + 1, element.options[i][j]);
        }
        printf("Your answer (1-4): ");
        scanf("%d", &answer);
        if (answer - 1 == element.correct_answer[i]) {
            printf("\033[1;32mCorrect!\033[0m\n"); // Correct answer in green
        } else {
            printf("\033[1;31mWrong! The correct answer was: %s\033[0m\n", element.options[i][element.correct_answer[i]]); // Wrong in red
        }
    }
}

int main() {
    printf("\033[1;36m"); // Cyan text for the header
    printf("*****************************************\n");
    printf("       The Periodic Table Quiz Program   \n");
    printf("*****************************************\n");
    printf("\033[0m"); // Reset text color

    Element elements[MAX_ELEMENTS];
    
    initialize_elements(elements);
    display_welcome_message();

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        display_element_quiz(elements[i]);
    }

    printf("\n\033[1;35mThank you for playing the Periodic Table Quiz!\033[0m\n"); // Magenta for thank you message

    return 0;
}