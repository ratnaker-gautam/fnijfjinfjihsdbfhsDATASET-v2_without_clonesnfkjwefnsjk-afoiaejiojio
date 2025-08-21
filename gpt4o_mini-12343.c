//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function prototypes
void generateTheory(char *theory);
void appendRandomElement(char *destination, const char *source);
void createWordsArray(char words[][30], int *size);
void shuffleArray(char *array[], int size);

// Constants for the conspiracy theories
#define MAX_WORDS 10
#define MAX_THEORY_LENGTH 500

const char *subjects[] = {
    "aliens", "lizards", "Illuminati", "Bigfoot", "ghosts",
    "secret societies", "vaccines", "5G technology", "microchips", "time travelers"
};

const char *verbs[] = {
    "control", "monitor", "manipulate", "influence", "eradicate",
    "isolate", "hypnotize", "enslave", "capture", "transform"
};

const char *objects[] = {
    "the government", "the media", "the people", "our minds", "the economy",
    "the environment", "the schools", "our dreams", "history", "our future"
};

const char *locations[] = {
    "the moon", "Area 51", "a remote island", "the Bermuda Triangle", "inside a volcano",
    "the basement of the White House", "the depths of the ocean", "a secret laboratory",
    "the pyramids", "the underground city"
};

// Random conspiracy theory generator
void generateTheory(char *theory) {
    strcpy(theory, "The ");
    appendRandomElement(theory, subjects[rand() % (sizeof(subjects) / sizeof(subjects[0]))]);
    strcat(theory, " ");
    appendRandomElement(theory, verbs[rand() % (sizeof(verbs) / sizeof(verbs[0]))]);
    strcat(theory, " ");
    appendRandomElement(theory, objects[rand() % (sizeof(objects) / sizeof(objects[0]))]);
    strcat(theory, " using ");
    appendRandomElement(theory, locations[rand() % (sizeof(locations) / sizeof(locations[0]))]);
    strcat(theory, ".");
}

void appendRandomElement(char *destination, const char *source) {
    strcat(destination, source);
}

void createWordsArray(char words[][30], int *size) {
    // Load random words into the array
    int i = 0;
    for (i = 0; i < 10; i++) {
        snprintf(words[i], 30, "word_%d", rand() % 100);
    }
    *size = i;
}

void shuffleArray(char *array[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char *temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char theory[MAX_THEORY_LENGTH];
    generateTheory(theory);

    printf("Generated Conspiracy Theory:\n");
    printf("%s\n", theory);

    // Adding more randomness with a word array
    char words[10][30];
    int size;
    createWordsArray(words, &size);

    printf("Random Words:\n");
    for (int i = 0; i < size; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    // Shuffling the words array
    shuffleArray((char **)words, size);
    printf("Shuffled Random Words:\n");
    for (int i = 0; i < size; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    return 0;
}