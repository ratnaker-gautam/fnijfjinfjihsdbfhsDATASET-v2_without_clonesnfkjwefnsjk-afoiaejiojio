//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_SIZE 100
#define MAX_ALIEN_WORD_SIZE 20
#define DICTIONARY_SIZE 10

// Structure to hold alien translations
typedef struct {
    char english[MAX_ALIEN_WORD_SIZE];
    char alien[MAX_ALIEN_WORD_SIZE];
} Translation;

// Function prototypes
void initialize_dictionary(Translation dictionary[]);
void translate_to_alien(const Translation dictionary[], const char* input, char* output);
void translate_to_english(const Translation dictionary[], const char* input, char* output);
void print_menu();
void clear_buffer();

int main() {
    Translation dictionary[DICTIONARY_SIZE];
    char input[MAX_STRING_SIZE];
    char output[MAX_STRING_SIZE];
    int choice;

    initialize_dictionary(dictionary);

    while (1) {
        print_menu();
        printf("Choose an option (1-3): ");
        scanf("%d", &choice);
        clear_buffer(); // Clear input buffer

        if (choice == 1) {
            printf("Enter English text to translate to Alien: ");
            fgets(input, MAX_STRING_SIZE, stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline
            translate_to_alien(dictionary, input, output);
            printf("Alien Translation: %s\n", output);
        } else if (choice == 2) {
            printf("Enter Alien text to translate to English: ");
            fgets(input, MAX_STRING_SIZE, stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline
            translate_to_english(dictionary, input, output);
            printf("English Translation: %s\n", output);
        } else if (choice == 3) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void initialize_dictionary(Translation dictionary[]) {
    // English to Alien dictionary entries
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "glorp");

    strcpy(dictionary[1].english, "world");
    strcpy(dictionary[1].alien, "blip");

    strcpy(dictionary[2].english, "friend");
    strcpy(dictionary[2].alien, "zok");

    strcpy(dictionary[3].english, "life");
    strcpy(dictionary[3].alien, "fizz");

    strcpy(dictionary[4].english, "love");
    strcpy(dictionary[4].alien, "woop");

    strcpy(dictionary[5].english, "enemy");
    strcpy(dictionary[5].alien, "gork");

    strcpy(dictionary[6].english, "star");
    strcpy(dictionary[6].alien, "twirl");

    strcpy(dictionary[7].english, "moon");
    strcpy(dictionary[7].alien, "shaa");

    strcpy(dictionary[8].english, "planet");
    strcpy(dictionary[8].alien, "kroosh");

    strcpy(dictionary[9].english, "universe");
    strcpy(dictionary[9].alien, "zlee");

}

void translate_to_alien(const Translation dictionary[], const char* input, char* output) {
    char translated[MAX_STRING_SIZE] = "";
    char* token = strtok(input, " ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                strcat(translated, dictionary[i].alien);
                strcat(translated, " "); // add space between words
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(translated, token); // keep original word if not found
            strcat(translated, " ");
        }
        token = strtok(NULL, " ");
    }

    strcpy(output, translated);
}

void translate_to_english(const Translation dictionary[], const char* input, char* output) {
    char translated[MAX_STRING_SIZE] = "";
    char* token = strtok(input, " ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, dictionary[i].alien) == 0) {
                strcat(translated, dictionary[i].english);
                strcat(translated, " "); // add space between words
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(translated, token); // keep original word if not found
            strcat(translated, " ");
        }
        token = strtok(NULL, " ");
    }

    strcpy(output, translated);
}

void print_menu() {
    printf("\n--- Alien Language Translator ---\n");
    printf("1. Translate English to Alien\n");
    printf("2. Translate Alien to English\n");
    printf("3. Exit\n");
}

void clear_buffer() {
    while (getchar() != '\n'); // Clear input buffer
}