//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_ELEMENTS 110
#define NUM_QUESTIONS 20

typedef struct {
    char name[10];
    int atomic_number;
    char symbol[3];
    int group;
    int period;
    char description[100];
} Element;

Element elements[NUM_ELEMENTS] = {
    { "H", 1, "H", 1, 1, "Hydrogen" },
    { "He", 2, "He", 2, 1, "Helium" },
    //... remaining elements...
};

int main(void) {
    int i, j, k;
    char choice[10], answer[10];
    int num_correct = 0;

    // Print out the periodic table
    printf("Periodic Table Quiz\n");
    for (i = 1; i <= 7; i++) {
        printf("Group %d:\n", i);
        for (j = 0; j < NUM_ELEMENTS / 7; j++) {
            for (k = 0; k < 7; k++) {
                printf("%2d", j * 7 + k + 1);
                if (j == 6) {
                    printf("\n");
                } else {
                    printf(" ");
                }
            }
        }
        printf("\n");
        for (j = 0; j < NUM_ELEMENTS / 7; j++) {
            for (k = 0; k < 7; k++) {
                printf("%s", elements[j * 7 + k].name);
                if (j == 6) {
                    printf("\n");
                } else {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }

    // Start the quiz
    for (i = 0; i < NUM_QUESTIONS; i++) {
        printf("Question %d:\n", i + 1);
        printf("What is the symbol for element %d?\n", i + 1);
        scanf("%s", choice);
        if (strcmp(choice, elements[i + 1].symbol) == 0) {
            printf("Correct!\n");
            num_correct++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[i + 1].symbol);
        }
        printf("Question %d:\n", i + 1);
        printf("What is the atomic number of element %d?\n", i + 1);
        scanf("%s", answer);
        if (atoi(answer) == elements[i + 1].atomic_number) {
            printf("Correct!\n");
            num_correct++;
        } else {
            printf("Incorrect. The correct answer is %d.\n", elements[i + 1].atomic_number);
        }
    }

    // Print the final score
    printf("You got %d correct out of %d questions.\n", num_correct, NUM_QUESTIONS);
    printf("Your final score is %.2f%%\n", (double) num_correct / (double) NUM_QUESTIONS * 100);

    return 0;
}