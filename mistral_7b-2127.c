//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STRING_LENGTH 1000
#define NUM_OF_STRINGS 10

void print_string(char *str) {
    printf("\033[1;31m"); // Set text color to red
    printf("%s\033[0m", str);
}

void generate_random_string(char *str) {
    time_t t;
    int i;

    for (i = 0; i < MAX_STRING_LENGTH; i++) {
        time(&t);
        str[i] = 'A' + (rand() % 26);
    }
    str[MAX_STRING_LENGTH] = '\0';
}

int main() {
    int i;
    int score = 0;
    char strings[NUM_OF_STRINGS][MAX_STRING_LENGTH];

    printf("\033[1;32m"); // Set text color to green
    printf("*************************************************\n");
    printf("** Welcome to the C Typing Speed Test Shocker! **\n");
    printf("**                                            **\n");
    printf("*************************************************\n");
    printf("\033[0m");

    for (i = 0; i < NUM_OF_STRINGS; i++) {
        generate_random_string(strings[i]);
        printf("\n\033[1;33m"); // Set text color to yellow
        printf("Type the following string as fast as you can:\n");
        printf("\033[0m");
        printf("\033[1;34m"); // Set text color to blue
        print_string(strings[i]);
        printf("\033[0m");

        char user_input[MAX_STRING_LENGTH];
        fgets(user_input, sizeof(user_input), stdin);
        user_input[strcspn(user_input, "\n")] = '\0';

        if (strcmp(strings[i], user_input) == 0) {
            printf("\033[1;32m"); // Set text color to green
            printf("Correct! Keep going!\n");
            score++;
        } else {
            printf("\033[1;31m"); // Set text color to red
            printf("Incorrect! Try again.\n");
        }
    }

    printf("\n\033[1;33m"); // Set text color to yellow
    printf("Your final score is %d.\n", score);
    printf("\n");

    return 0;
}