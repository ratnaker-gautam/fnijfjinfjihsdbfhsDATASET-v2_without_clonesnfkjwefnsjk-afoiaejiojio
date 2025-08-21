//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 10
#define NUM_SEQUENCES 5

void print_sequence(int *sequence, int length) {
    for (int i = 0; i < length; i++) {
        printf("%d ", sequence[i]);
    }
    printf("\n");
}

int generate_sequence(int *sequence, int *length) {
    int numbers[MAX_SEQUENCE_LENGTH];
    int r;

    for (int i = 0; i < *length; i++) {
        numbers[i] = rand() % 10 + 1;
        sequence[i] = numbers[i];
    }

    *length = rand() % (*length + 1) + 1;

    for (int i = *length; i < *length + (MAX_SEQUENCE_LENGTH - *length); i++) {
        r = rand() % (*length + 1);
        if (r < *length) {
            sequence[i] = sequence[r];
        } else {
            sequence[i] = numbers[rand() % (*length + 1)];
        }
    }

    return *length;
}

int main() {
    int sequence[MAX_SEQUENCE_LENGTH * NUM_SEQUENCES];
    int length = 0, success = 0, failure = 0;
    int user_input, guessed_correctly = 0;

    srand(time(NULL));

    printf("---%s---\n", "The Great Sherlock Holmes' Memory Game");
    printf("It is a capital mistake to theorize before one has data.\n");

    while (success < NUM_SEQUENCES && failure < 3) {
        generate_sequence(sequence, &length);
        print_sequence(sequence, length);

        for (int i = 0; i < length; i++) {
            scanf("%d", &user_input);

            if (user_input == sequence[i]) {
                guessed_correctly++;
            }

            if (i == length - 1 && guessed_correctly == length) {
                printf("Bravo, Watson! You've remembered the sequence correctly.\n");
                success++;
                guessed_correctly = 0;
                length = 0;

                if (success == NUM_SEQUENCES) {
                    printf("---%s---\n", "You have won the game!");
                    return 0;
                }

                generate_sequence(sequence, &length);
                print_sequence(sequence, length);
            } else {
                printf("Incorrect, Watson! Please try again.\n");
                failure++;

                if (failure == 3) {
                    printf("---%s---\n", "Game Over. Better luck next time.");
                    return 0;
                }

                length = 0;
                guessed_correctly = 0;
            }
        }
    }

    return 0;
}