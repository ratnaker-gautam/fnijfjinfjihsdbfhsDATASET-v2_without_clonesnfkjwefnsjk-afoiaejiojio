//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_ELEMENTS 118

struct element {
    char symbol[5];
    int atomic_number;
    char name[30];
    char group[10];
    char period[10];
    int group_number;
    int block;
    int mass;
    int atomic_mass;
};

struct element elements[NUM_ELEMENTS] = {
    // Define elements here
};

int main() {
    printf("Welcome to the C Periodic Table Quiz!\n");
    printf("Please enter your name: ");
    char name[100];
    fgets(name, sizeof(name), stdin);
    printf("Welcome, %s!\n", name);

    int correct_answers = 0;

    int element_index = 0;
    while (element_index < NUM_ELEMENTS) {
        printf("\nQuestion %d:\n", element_index + 1);
        printf("What is the atomic number of %s?\n", elements[element_index].symbol);
        printf("A) %d\n", elements[element_index].atomic_number);
        printf("B) %d\n", elements[element_index].atomic_number + 1);
        printf("C) %d\n", elements[element_index].atomic_number + 2);
        printf("D) %d\n", elements[element_index].atomic_number + 3);
        printf("Answer: ");
        char answer[10];
        fgets(answer, sizeof(answer), stdin);
        int selected_option = 0;
        if (strcmp(answer, "A") == 0) {
            selected_option = 0;
        } else if (strcmp(answer, "B") == 0) {
            selected_option = 1;
        } else if (strcmp(answer, "C") == 0) {
            selected_option = 2;
        } else if (strcmp(answer, "D") == 0) {
            selected_option = 3;
        } else {
            printf("Invalid answer!\n");
            continue;
        }
        if (selected_option == elements[element_index].atomic_number) {
            correct_answers++;
            printf("Correct!\n");
        } else {
            printf("Incorrect.\n");
        }
        printf("---\n");
        element_index++;
    }

    printf("Your score is %d out of %d.\n", correct_answers, NUM_ELEMENTS);
    printf("Congratulations!\n");

    return 0;
}