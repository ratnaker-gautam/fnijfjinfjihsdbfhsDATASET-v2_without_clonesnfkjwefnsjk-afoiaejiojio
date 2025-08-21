//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 10
#define NUM_ELEMENTS 4

int sequence[MAX_SEQUENCE_LENGTH];
int user_input[MAX_SEQUENCE_LENGTH];
int current_sequence_length = 0;

void generate_sequence() {
    int i;
    for (i = 0; i < current_sequence_length; i++) {
        sequence[i] = rand() % NUM_ELEMENTS;
    }
}

void print_sequence() {
    int i;
    printf("Your sequence: ");
    for (i = 0; i < current_sequence_length; i++) {
        printf("%d ", sequence[i]);
    }
    printf("\n");
}

void check_input(int input) {
    if (input >= 0 && input < NUM_ELEMENTS) {
        printf("Correct!\n");
    } else {
        printf("Incorrect! Try again.\n");
        current_sequence_length--;
    }
}

int main() {
    srand(time(NULL));
    int game_over = 0;

    printf("Welcome to the Memory Game!\n");
    generate_sequence();
    print_sequence();

    while (!game_over) {
        int user_input;
        scanf("%d", &user_input);
        check_input(user_input);

        if (current_sequence_length == MAX_SEQUENCE_LENGTH) {
            printf("Congratulations! You have memorized the sequence of length %d.\n", current_sequence_length);
            game_over = 1;
        } else {
            generate_sequence();
            print_sequence();
            current_sequence_length++;
        }
    }

    return 0;
}