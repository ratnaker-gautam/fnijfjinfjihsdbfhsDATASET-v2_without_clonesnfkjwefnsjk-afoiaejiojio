//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 100
#define DICT_SIZE 10

// Structure to hold the dictionary entry
typedef struct {
    char *english;
    char *xenthar;
} DictionaryEntry;

// Function prototypes
void initializeDictionary(DictionaryEntry dict[]);
void translateToXenthar(char *input, DictionaryEntry dict[]);
void printXentharTranslation(DictionaryEntry dict[]);

int main() {
    DictionaryEntry dictionary[DICT_SIZE];
    char input[MAX_LEN];

    // Initialize the dictionary
    initializeDictionary(dictionary);

    printf("Welcome to the Alien Language Translator (Xenthar)!\n");
    printf("Enter an English phrase to translate (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LEN, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting translator. Farewell!\n");
            break;
        }

        translateToXenthar(input, dictionary);
    }

    return 0;
}

// Function to initialize the dictionary with English to Xenthar mappings
void initializeDictionary(DictionaryEntry dict[]) {
    dict[0].english = "hello";
    dict[0].xenthar = "kwarif";

    dict[1].english = "goodbye";
    dict[1].xenthar = "shalaq";

    dict[2].english = "friend";
    dict[2].xenthar = "nothar";

    dict[3].english = "love";
    dict[3].xenthar = "yarvok";

    dict[4].english = "peace";
    dict[4].xenthar = "zolath";

    dict[5].english = "help";
    dict[5].xenthar = "grotan";

    dict[6].english = "yes";
    dict[6].xenthar = "drax";

    dict[7].english = "no";
    dict[7].xenthar = "nulk";

    dict[8].english = "please";
    dict[8].xenthar = "quorath";

    dict[9].english = "thank you";
    dict[9].xenthar = "xenathro";
}

// Function to translate the input phrase into Xenthar
void translateToXenthar(char *input, DictionaryEntry dict[]) {
    char *token;
    int translated = 0;

    // Tokenize the phrase based on spaces
    token = strtok(input, " ");
    printf("Xenthar translation: ");

    while (token != NULL) {
        translated = 0;

        // Check if the word matches any in the dictionary
        for (int i = 0; i < DICT_SIZE; i++) {
            if (strcmp(token, dict[i].english) == 0) {
                printf("%s ", dict[i].xenthar);
                translated = 1;
                break;
            }
        }

        // If no match found, retain the original word
        if (!translated) {
            printf("%s ", token);
        }

        token = strtok(NULL, " ");
    }
    printf("\n");
}