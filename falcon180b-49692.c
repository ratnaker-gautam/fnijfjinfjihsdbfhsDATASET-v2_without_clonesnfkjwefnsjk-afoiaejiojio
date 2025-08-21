//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    int num_questions = 10;
    int num_elements = 118;
    int num_choices = 4;
    int num_correct = 0;
    int num_incorrect = 0;
    int score = 0;
    int element_index;
    int choice_index;
    int correct_answer;
    int user_answer;
    char *elements[num_elements];
    char *choices[num_choices];

    // Initialize elements array
    for (int i = 0; i < num_elements; i++) {
        elements[i] = (char*) malloc(20);
        sprintf(elements[i], "Element %d", i+1);
    }

    // Initialize choices array
    for (int i = 0; i < num_choices; i++) {
        choices[i] = (char*) malloc(50);
        sprintf(choices[i], "Choice %d", i+1);
    }

    // Shuffle elements array
    for (int i = 0; i < num_elements; i++) {
        int rand_index = rand() % num_elements;
        char *temp = elements[i];
        elements[i] = elements[rand_index];
        elements[rand_index] = temp;
    }

    // Ask questions
    for (int i = 0; i < num_questions; i++) {
        element_index = rand() % num_elements;
        correct_answer = rand() % num_choices;
        choice_index = -1;
        while (choice_index == -1 || choice_index == correct_answer) {
            choice_index = rand() % num_choices;
        }
        choices[correct_answer] = elements[element_index];
        choices[choice_index] = elements[element_index];
        printf("Question %d:\n", i+1);
        for (int j = 0; j < num_choices; j++) {
            printf("%s\n", choices[j]);
        }
        scanf("%d", &user_answer);
        if (user_answer == correct_answer) {
            num_correct++;
        } else {
            num_incorrect++;
        }
    }

    // Calculate score
    score = (num_correct * 10) + (num_incorrect * 5);

    // Print results
    printf("You got %d out of %d questions correct.\n", num_correct, num_questions);
    printf("Your score is %d out of %d.\n", score, num_questions);

    return 0;
}