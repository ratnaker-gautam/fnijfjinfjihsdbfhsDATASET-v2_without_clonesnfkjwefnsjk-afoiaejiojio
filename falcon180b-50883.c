//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 100
#define MAX_LENGTH 100

char theories[MAX_THEORIES][MAX_LENGTH];
int num_theories = 0;

void generate_theory(char *theory) {
    char noun1[10], noun2[10], verb[10], preposition[10];
    char article1 = 'a', article2 = 'a';
    if (rand() % 2) {
        article1 = 'an';
    }
    if (rand() % 2) {
        article2 = 'an';
    }
    sprintf(noun1, "%s %s", article1, "government");
    sprintf(noun2, "%s %s", article2, "conspiracy");
    sprintf(verb, "%s %s %s", "is", "behind", "the");
    sprintf(preposition, "%s %s", "in", "cahoots with");
    strcat(theory, noun1);
    strcat(theory, " ");
    strcat(theory, verb);
    strcat(theory, " ");
    strcat(theory, preposition);
    strcat(theory, " ");
    strcat(theory, noun2);
    strcat(theory, ".");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(theories[i]);
        num_theories++;
    }
    int choice;
    while (1) {
        printf("Enter a number between 1 and %d to generate a random conspiracy theory:\n", num_theories);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= num_theories) {
            printf("Conspiracy Theory #%d: %s\n", choice, theories[choice - 1]);
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}