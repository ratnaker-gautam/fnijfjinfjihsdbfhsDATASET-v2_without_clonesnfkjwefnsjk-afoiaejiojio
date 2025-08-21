//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num_elements, num_questions, correct_answers = 0;
    float score;
    char choice;
    struct element {
        char symbol;
        char name;
        int atomic_number;
        int atomic_weight;
    } elements[118];

    srand(time(NULL));

    // Fill the elements array with random elements
    for (int i = 0; i < 118; i++) {
        elements[i].symbol = 'A' + rand() % 26;
        elements[i].name = "Element " + rand() % 100;
        elements[i].atomic_number = rand() % 118;
        elements[i].atomic_weight = rand() % 1000;
    }

    // Get number of elements to quiz on
    printf("How many elements do you want to quiz on? ");
    scanf("%d", &num_elements);

    // Get number of questions
    printf("How many questions do you want to answer? ");
    scanf("%d", &num_questions);

    // Start the quiz
    for (int i = 0; i < num_questions; i++) {
        int index = rand() % num_elements;
        printf("Question %d:\n", i+1);
        printf("Symbol: %c\n", elements[index].symbol);
        printf("Name: %s\n", elements[index].name);
        printf("Atomic Number: %d\n", elements[index].atomic_number);
        printf("Atomic Weight: %d\n", elements[index].atomic_weight);

        printf("What is the atomic number of this element? ");
        scanf("%d", &choice);

        if (choice == elements[index].atomic_number) {
            correct_answers++;
        }
    }

    // Calculate score
    score = (float)correct_answers / num_questions * 100;

    // Print results
    printf("\nYou got %d out of %d questions correct (%.2f%%).\n", correct_answers, num_questions, score);

    return 0;
}