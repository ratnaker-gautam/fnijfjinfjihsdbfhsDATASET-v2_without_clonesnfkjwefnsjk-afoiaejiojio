//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118

struct element {
    char symbol[3];
    char name[20];
    int atomic_number;
    int atomic_mass;
};

void print_element(struct element element) {
    printf("Symbol: %s\n", element.symbol);
    printf("Name: %s\n", element.name);
    printf("Atomic Number: %d\n", element.atomic_number);
    printf("Atomic Mass: %d\n\n", element.atomic_mass);
}

void quiz() {
    int score = 0;
    int i;
    struct element quiz_elements[NUM_ELEMENTS];

    srand(time(NULL));
    for (i = 0; i < NUM_ELEMENTS; i++) {
        quiz_elements[i].symbol[0] = 'A' + i;
        quiz_elements[i].symbol[1] = 'A' + i;
        quiz_elements[i].symbol[2] = '\0';
        quiz_elements[i].name[0] = '\0';
        quiz_elements[i].atomic_number = i + 1;
        quiz_elements[i].atomic_mass = i * 10;
    }

    int num_questions = rand() % 10 + 1;

    for (i = 0; i < num_questions; i++) {
        int index = rand() % NUM_ELEMENTS;
        printf("Question %d: ", i + 1);
        print_element(quiz_elements[index]);
        char input[20];
        scanf("%s", input);

        if (strcmp(input, quiz_elements[index].symbol) == 0) {
            score++;
        }
    }

    printf("Your score is: %d out of %d\n", score, num_questions);
}

int main() {
    printf("Welcome to the Periodic Table Quiz!\n");
    quiz();
    return 0;
}