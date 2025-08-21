//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table
#define MAX_ATTEMPTS 5 // Maximum number of attempts for each question
#define CORRECT_SCORE 1 // Score for a correct answer
#define INCORRECT_SCORE 0 // Score for an incorrect answer

struct Element {
    char symbol[3];
    char name;
    int atomicNumber;
    int group;
    int period;
};

void generateRandomElement(struct Element *element) {
    element->symbol[0] = 'A' + rand() % 26;
    element->symbol[1] = 'A' + rand() % 26;
    element->symbol[2] = '\0';

    element->name = 'A' + rand() % 26;

    element->atomicNumber = rand() % 118 + 1;

    element->group = rand() % 18;

    element->period = rand() % 7;
}

void printElement(struct Element element) {
    printf("Symbol: %s\n", element.symbol);
    printf("Name: %c\n", element.name);
    printf("Atomic Number: %d\n", element.atomicNumber);
    printf("Group: %d\n", element.group);
    printf("Period: %d\n\n", element.period);
}

int main() {
    srand(time(NULL));

    int score = 0;
    int attempts = 0;

    struct Element element;

    while (attempts < MAX_ATTEMPTS) {
        generateRandomElement(&element);

        int userAnswer = 0;

        while (userAnswer!= CORRECT_SCORE && userAnswer!= INCORRECT_SCORE) {
            printf("What is the symbol for the element with atomic number %d? ", element.atomicNumber);
            scanf("%d", &userAnswer);

            if (userAnswer == CORRECT_SCORE) {
                printf("Correct!\n");
                score++;
            } else {
                printf("Incorrect.\n");
            }

            attempts++;

            if (attempts == MAX_ATTEMPTS) {
                printf("You've reached the maximum number of attempts for this question.\n");
                break;
            }
        }

        attempts = 0;
    }

    printf("Your final score is %d out of %d.\n", score, MAX_ELEMENTS);

    return 0;
}