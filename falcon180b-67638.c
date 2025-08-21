//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_QUESTIONS 10
#define MAX_ELEMENT_NAME_LENGTH 50

typedef struct {
    char symbol[3];
    char name[MAX_ELEMENT_NAME_LENGTH];
    int atomic_number;
    int group;
    int period;
} Element;

Element elements[NUM_ELEMENTS] = {
    {"H", "Hydrogen", 1, 1, 1},
    {"He", "Helium", 2, 18, 1},
    {"Li", "Lithium", 3, 1, 2},
    {"Be", "Beryllium", 4, 2, 2},
    {"B", "Boron", 5, 13, 2},
    {"C", "Carbon", 6, 14, 2},
    {"N", "Nitrogen", 7, 15, 2},
    {"O", "Oxygen", 8, 16, 2},
    {"F", "Fluorine", 9, 17, 2},
    {"Ne", "Neon", 10, 18, 2}
};

void shuffle_array(Element arr[], int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        Element temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    shuffle_array(elements, NUM_ELEMENTS);

    int num_correct = 0;
    int num_incorrect = 0;

    for (int i = 0; i < NUM_QUESTIONS; i++) {
        Element current_element = elements[i];
        int correct_answer = 0;

        printf("Question %d:\n", i + 1);
        printf("Symbol: %s\n", current_element.symbol);
        printf("Name: %s\n", current_element.name);
        printf("Atomic Number: %d\n", current_element.atomic_number);
        printf("Group: ");
        for (int j = 1; j <= 18; j++) {
            if (current_element.group == j) {
                printf("%d ", j);
            }
        }
        printf("\nPeriod: %d\n", current_element.period);

        printf("Enter your answer: ");
        scanf("%d", &correct_answer);

        if (correct_answer == current_element.atomic_number) {
            num_correct++;
        } else {
            num_incorrect++;
        }
    }

    printf("\nYou got %d out of %d questions correct.\n", num_correct, NUM_QUESTIONS);

    return 0;
}