//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 256

typedef struct {
    char english[MAX_WORD_LENGTH]; // English word
    char alien[MAX_WORD_LENGTH];   // Translated alien word
} DictionaryEntry;

typedef struct {
    DictionaryEntry entries[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

// Function prototypes
void load_dictionary(Dictionary *dict, const char *filename);
void translate_to_alien(Dictionary *dict, const char *input);
void translate_to_english(Dictionary *dict, const char *input);
void display_dictionary(Dictionary *dict);
void display_menu();

int main() {
    Dictionary dict;
    dict.size = 0;

    // Load the alien dictionary from a file
    load_dictionary(&dict, "alien_dictionary.txt");

    char input[MAX_WORD_LENGTH];
    int choice;

    while (1) {
        display_menu();
        printf("Choose an option (1/2/3/4): ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        if (choice == 4) {
            printf("Exiting the Cyberpunk Alien Language Translator...\n");
            break;
        }

        printf("Enter the phrase you want to translate: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        switch (choice) {
            case 1:
                translate_to_alien(&dict, input);
                break;
            case 2:
                translate_to_english(&dict, input);
                break;
            case 3:
                display_dictionary(&dict);
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}

void load_dictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open dictionary file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fscanf(file, "%s %s", dict->entries[dict->size].english, dict->entries[dict->size].alien) != EOF) {
        dict->size++;
        if (dict->size >= MAX_DICTIONARY_SIZE) {
            fprintf(stderr, "Warning: Dictionary size limit reached.\n");
            break;
        }
    }

    fclose(file);
}

void translate_to_alien(Dictionary *dict, const char *input) {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH * MAX_DICTIONARY_SIZE] = "";
    char *token = strtok((char *)input, " ");

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < dict->size; i++) {
            if (strcmp(token, dict->entries[i].english) == 0) {
                strcat(translation, dict->entries[i].alien);
                strcat(translation, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(translation, token); // Keep the original word if not found
            strcat(translation, " ");
        }
        token = strtok(NULL, " ");
    }

    printf("Translated to alien: %s\n", translation);
}

void translate_to_english(Dictionary *dict, const char *input) {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH * MAX_DICTIONARY_SIZE] = "";
    char *token = strtok((char *)input, " ");

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < dict->size; i++) {
            if (strcmp(token, dict->entries[i].alien) == 0) {
                strcat(translation, dict->entries[i].english);
                strcat(translation, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(translation, token); // Keep the original word if not found
            strcat(translation, " ");
        }
        token = strtok(NULL, " ");
    }

    printf("Translated to English: %s\n", translation);
}

void display_dictionary(Dictionary *dict) {
    printf("=== Alien Dictionary ===\n");
    for (int i = 0; i < dict->size; i++) {
        printf("%s -> %s\n", dict->entries[i].english, dict->entries[i].alien);
    }
    printf("========================\n");
}

void display_menu() {
    printf("\n=== Cyberpunk Alien Language Translator ===\n");
    printf("1. Translate English to Alien\n");
    printf("2. Translate Alien to English\n");
    printf("3. Display Dictionary\n");
    printf("4. Exit\n");
}