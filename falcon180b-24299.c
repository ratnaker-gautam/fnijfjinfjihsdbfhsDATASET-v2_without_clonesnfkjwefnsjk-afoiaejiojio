//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_QUESTIONS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    char category[8];
};

struct element elements[NUM_ELEMENTS] = {
    {"H", 'H', 1, "Nonmetal"},
    {"He", 'He', 2, "Noble gas"},
    {"Li", 'Li', 3, "Alkali metal"},
    {"Be", 'Be', 4, "Alkaline earth metal"},
    {"B", 'B', 5, "Metalloid"},
    {"C", 'C', 6, "Nonmetal"},
    {"N", 'N', 7, "Nonmetal"},
    {"O", 'O', 8, "Nonmetal"},
    {"F", 'F', 9, "Halogen"},
    {"Ne", 'Ne', 10, "Noble gas"}
};

void print_element(struct element e) {
    printf("%-3s %-2c %-5d %s\n", e.symbol, e.atomic_number, e.name, e.category);
}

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
    int indices[NUM_ELEMENTS];
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        indices[i] = i;
    }
    shuffle_array(indices, NUM_ELEMENTS);

    for (int i = 0; i < NUM_QUESTIONS; i++) {
        int index = indices[i];
        printf("Question %d: What is the symbol for element %d?\n", i+1, elements[index].atomic_number);
        char input[4];
        scanf("%s", input);
        if (strcmp(input, elements[index].symbol) == 0) {
            score++;
        }
    }

    printf("Your final score is: %d/%d\n", score, NUM_QUESTIONS);

    return 0;
}