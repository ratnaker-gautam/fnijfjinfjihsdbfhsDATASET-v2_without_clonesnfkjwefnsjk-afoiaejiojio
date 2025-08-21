//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define NUM_QUESTIONS 10

struct element {
    char symbol[3];
    char name[20];
};

void print_element(struct element e) {
    printf("%s - %s\n", e.symbol, e.name);
}

int main() {
    srand(time(NULL));

    struct element elements[MAX_ELEMENTS] = {{"H", "Hydrogen"},
                                               {"He", "Helium"},
                                               {"Li", "Lithium"},
                                               {"Be", "Beryllium"},
                                               {"B", "Boron"},
                                               {"C", "Carbon"},
                                               {"N", "Nitrogen"},
                                               {"O", "Oxygen"},
                                               {"F", "Fluorine"},
                                               {"Ne", "Neon"}};

    int num_elements = sizeof(elements) / sizeof(struct element);
    int quiz_elements[NUM_QUESTIONS];
    int i, j;

    // Shuffle the elements
    for (i = 0; i < num_elements; i++) {
        int rand_index = rand() % num_elements;
        struct element temp = elements[i];
        elements[i] = elements[rand_index];
        elements[rand_index] = temp;
    }

    // Select quiz elements
    for (i = 0; i < NUM_QUESTIONS; i++) {
        do {
            j = rand() % num_elements;
        } while (quiz_elements[i] == j);
        quiz_elements[i] = j;
    }

    // Quiz loop
    int score = 0;
    for (i = 0; i < NUM_QUESTIONS; i++) {
        printf("Question %d: ", i + 1);
        print_element(elements[quiz_elements[i]]);
        char answer[20];
        scanf("%s", answer);

        if (strcmp(answer, elements[quiz_elements[i]].symbol) == 0 ||
            strcmp(answer, elements[quiz_elements[i]].name) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect.\n");
        }
    }

    // Print score
    printf("Your score is %d out of %d.\n", score, NUM_QUESTIONS);

    return 0;
}