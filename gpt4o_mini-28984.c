//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

const char* surreal_sentences[] = {
    "The moon danced on a bed of clouds.",
    "Whales sang lullabies to the sleeping sun.",
    "Time wears a hat made of forgotten dreams.",
    "Trees whispered secrets to the wandering wind.",
    "The ocean spilled its thoughts onto the shore.",
    "Stars are the eyes of the forgotten nights.",
    "Mountains are but shadows of ancient giants.",
    "Flowers wear crowns of thorns in the garden of despair.",
    "Rainbows are the bridges between the worlds of sanity and chaos.",
    "A cat once painted the sky with butterfly thoughts."
};

const char* cat_language[] = {
    "meow", "purrr", "mew", "hiss", "scratch",
    "snuggle", "pounce", "yowl", "chirp", "chatter"
};

void surreal_print(const char* input) {
    printf("%s", input);

    // Pick a random surreal sentence and print it.
    int index = rand() % (sizeof(surreal_sentences) / sizeof(surreal_sentences[0]));
    printf(" -> %s\n", surreal_sentences[index]);
}

void cat_language_translate(const char* input) {
    char translation[MAX_LENGTH];
    int len = strlen(input);
    int j = 0;

    for (int i = 0; i < len; i++) {
        if (input[i] == 'm') {
            strcpy(&translation[j], "meow ");
            j += 5;
        } else if (input[i] == 'p') {
            strcpy(&translation[j], "purrr ");
            j += 6;
        } else if (input[i] == 's') {
            strcpy(&translation[j], "snuggle ");
            j += 8;
        } else if (input[i] == 'c') {
            strcpy(&translation[j], "chatter ");
            j += 8;
        } else if (input[i] == 'h') {
            strcpy(&translation[j], "hiss ");
            j += 5;
        } else if (input[i] == 'y') {
            strcpy(&translation[j], "yowl ");
            j += 5;
        } else {
            translation[j++] = input[i];
        }
    }
    translation[j] = '\0';

    surreal_print(translation);
}

void whimsical_scenario() {
    printf("Enter a sentence to speak in the Cat Language:\n");
    
    char input[MAX_LENGTH];
    while (fgets(input, MAX_LENGTH, stdin) != NULL) {
        // Remove newline character.
        input[strcspn(input, "\n")] = 0; 

        if (strcmp(input, "exit") == 0) {
            printf("The cat bids you farewell.\n");
            break;
        }

        cat_language_translate(input);
        printf("Enter another sentence or type 'exit' to quit:\n");
    }
}

int main() {
    srand(time(NULL));  // Initialize the random seed based on current time.
    whimsical_scenario();
    return 0;
}