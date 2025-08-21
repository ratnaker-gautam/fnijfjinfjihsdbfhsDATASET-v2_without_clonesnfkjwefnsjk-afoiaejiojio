//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_QUESTIONS 10

struct element {
    char name[3];
    char symbol[3];
    int atomic_number;
    float atomic_weight;
};

struct element elements[NUM_ELEMENTS] = {
    {"H", "H", 1, 1.008},
    {"He", "He", 2, 4.003},
    {"Li", "Li", 3, 6.941},
    {"Be", "B", 4, 9.012},
    {"B", "B", 5, 10.81},
    {"C", "C", 6, 12.01},
    {"N", "N", 7, 14.01},
    {"O", "O", 8, 15.99},
    {"F", "F", 9, 18.99},
    {"Ne", "Ne", 10, 20.18}
};

void shuffle_array(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n; i++) {
        j = rand() % n;
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int i, j, score = 0, num_correct = 0;
    char answer[4];
    srand(time(NULL));
    shuffle_array(elements, NUM_ELEMENTS);

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", NUM_QUESTIONS);

    for (i = 0; i < NUM_QUESTIONS; i++) {
        printf("Question %d: ", i + 1);
        printf("What is the symbol for element %s?\n", elements[i].name);
        scanf(" %s", answer);

        if (strcmp(answer, elements[i].symbol) == 0) {
            printf("Correct!\n");
            num_correct++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[i].symbol);
        }
    }

    printf("You got %d out of %d correct.\n", num_correct, NUM_QUESTIONS);
    return 0;
}