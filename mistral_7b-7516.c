//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    char symbol[3];
    char name[30];
    int atomic_number;
    int group_number;
} Element;

void init_elements(Element elements[], int size) {
    elements[0].atomic_number = 1;
    strcpy(elements[0].symbol, "H");
    strcpy(elements[0].name, "Hydrogen");
    elements[0].group_number = 1;

    elements[1].atomic_number = 2;
    strcpy(elements[1].symbol, "He");
    strcpy(elements[1].name, "Helium");
    elements[1].group_number = 18;

    elements[2].atomic_number = 6;
    strcpy(elements[2].symbol, "C");
    strcpy(elements[2].name, "Carbon");
    elements[2].group_number = 14;

    // Add other elements here

    for (int i = 3; i < size; i++) {
        elements[i].atomic_number = i + 1;
        sprintf(elements[i].symbol, "%d", i + 1);
        elements[i].group_number = i / 10;
    }
}

int main() {
    srand(time(NULL));

    const int NUM_ELEMENTS = 118;
    Element elements[NUM_ELEMENTS];
    init_elements(elements, NUM_ELEMENTS);

    int score = 0;
    int num_questions = 10;

    printf("Welcome to the Cyberpunk Elemental Quiz!\n");
    printf("You have %d questions to answer.\n", num_questions);

    for (int i = 0; i < num_questions; i++) {
        int random_index = rand() % NUM_ELEMENTS;
        Element current_element = elements[random_index];
        char question[50];

        if (i == num_questions - 1) {
            printf("\nLast question! For glory and neon-lit streets!\n");
        }

        sprintf(question, "Which element has the atomic number %d and is in group %d?\n", current_element.atomic_number, current_element.group_number);
        printf("%s", question);

        char answer[3];
        fgets(answer, sizeof(answer), stdin);
        answer[strlen(answer) - 1] = '\0'; // Remove newline character

        if (strlen(answer) != 2 || !isdigit(answer[0]) || !isdigit(answer[1])) {
            printf("Invalid input. Try again.\n");
            i--; // Decrease i to ask the same question again
            continue;
        }

        int user_answer = atoi(answer);

        if (user_answer == current_element.atomic_number && user_answer / 10 == current_element.group_number) {
            printf("Correct answer! You've got neon-lit streets in your future.\n");
            score++;
        } else {
            printf("Sorry, that's incorrect. The correct answer is %s (%d).\n", current_element.symbol, current_element.atomic_number);
        }
    }

    printf("\nYour final score is: %d\n", score);

    return 0;
}