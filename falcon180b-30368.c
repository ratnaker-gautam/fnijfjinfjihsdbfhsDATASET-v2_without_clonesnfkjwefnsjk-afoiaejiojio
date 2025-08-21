//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_QUESTIONS 10

typedef struct {
    char name[3];
    int atomic_number;
    char symbol[3];
} element;

element periodic_table[NUM_ELEMENTS] = {
    {"H", 1, "H"},
    {"He", 2, "He"},
    {"Li", 3, "Li"},
    {"Be", 4, "Be"},
    {"B", 5, "B"},
    {"C", 6, "C"},
    {"N", 7, "N"},
    {"O", 8, "O"},
    {"F", 9, "F"},
    {"Ne", 10, "Ne"}
};

void shuffle_array(int arr[], int n) {
    srand(time(0));
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int score = 0;
    int i, j;

    printf("Welcome to the Periodic Table Quiz!\n\n");

    for (i = 0; i < NUM_QUESTIONS; i++) {
        shuffle_array(periodic_table, NUM_ELEMENTS);
        int num_elements = rand() % NUM_ELEMENTS + 1;
        int num_correct = 0;

        printf("Question %d:\n", i + 1);

        for (j = 0; j < num_elements; j++) {
            printf("%s (%d) %c\n", periodic_table[j].name, periodic_table[j].atomic_number, periodic_table[j].symbol[0]);
        }

        int user_answer;
        scanf("%d", &user_answer);

        if (user_answer == periodic_table[0].atomic_number) {
            num_correct++;
            printf("Correct!\n");
        } else {
            printf("Incorrect.\n");
        }
    }

    printf("\nYour final score is: %d/%d\n", score, NUM_QUESTIONS * NUM_ELEMENTS);

    return 0;
}