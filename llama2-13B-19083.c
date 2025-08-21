//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 5

int main() {
    printf("Welcome to the land of happy code! \n");

    // Generate a random happy phrase
    char *happy_phrase = malloc(MAX_LENGTH * sizeof(char));
    srand(time(NULL));
    for (int i = 0; i < MAX_LENGTH; i++) {
        happy_phrase[i] = 'a' + (rand() % 26);
    }

    // Print the happy phrase in a fun font
    printf("🎉 %s 🎉\n", happy_phrase);

    // Ask the user for their name
    char name[MAX_LENGTH];
    printf("What's your name? ");
    fgets(name, MAX_LENGTH, stdin);

    // Print the name in a happy font
    printf("😊 %s 😊\n", name);

    // Ask the user if they want to generate another happy phrase
    char want_more[MAX_LENGTH];
    printf("Do you want more happiness? (y/n) ");
    fgets(want_more, MAX_LENGTH, stdin);

    // If the user wants more happiness, generate another phrase
    if (strcmp(want_more, "y") == 0) {
        generate_happy_phrase(happy_phrase);
    }

    // Free the memory allocated for the happy phrase
    free(happy_phrase);

    return 0;
}

void generate_happy_phrase(char *happy_phrase) {
    // Generate a random happy phrase
    for (int i = 0; i < MAX_LENGTH; i++) {
        happy_phrase[i] = 'a' + (rand() % 26);
    }
}