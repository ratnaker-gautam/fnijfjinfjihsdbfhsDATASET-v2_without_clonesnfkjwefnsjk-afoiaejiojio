//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_CAT_WORDS 100
#define WORD_LENGTH 20

// Define a structure to represent a word in Cat Language and its corresponding English word
typedef struct {
    char english[WORD_LENGTH];
    char cat[WORD_LENGTH];
} WordMapping;

// Function prototypes
void initialize_word_mappings(WordMapping *mappings);
void translate_to_cat(const char *input, WordMapping *mappings, char *output);
void translate_to_english(const char *input, WordMapping *mappings, char *output);
void perform_translation(const char *input, WordMapping *mappings, int direction);

// The main function
int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT];
    WordMapping mappings[MAX_CAT_WORDS];
    int direction;

    // Initialize word mappings
    initialize_word_mappings(mappings);

    // Infinit loop for user interaction
    while (1) {
        printf("Welcome to the Futuristic Cat Language Translator!\n");
        printf("Choose your translation direction:\n");
        printf("1. English to Cat Language\n");
        printf("2. Cat Language to English\n");
        printf("3. Exit\n");
        printf("Your choice: ");
        scanf("%d", &direction);
        getchar(); // Consume newline left over by scanf

        if (direction == 3) {
            printf("Shutting down the translator. Goodbye!\n");
            break;
        } else if (direction < 1 || direction > 3) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        printf("Enter your text: ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        // Perform translation based on user's choice
        perform_translation(input, mappings, direction);
    }

    return 0;
}

// Function to initialize word mappings
void initialize_word_mappings(WordMapping *mappings) {
    // Sample mappings
    strcpy(mappings[0].english, "hello");
    strcpy(mappings[0].cat, "meow");

    strcpy(mappings[1].english, "bye");
    strcpy(mappings[1].cat, "purr");

    strcpy(mappings[2].english, "food");
    strcpy(mappings[2].cat, "nomnom");

    strcpy(mappings[3].english, "friend");
    strcpy(mappings[3].cat, "paws");

    strcpy(mappings[4].english, "sleep");
    strcpy(mappings[4].cat, "snooze");

    // Placeholder for more mappings
    memset(mappings + 5, 0, sizeof(WordMapping) * (MAX_CAT_WORDS - 5)); // Clear the rest
}

// Function to translate English to Cat Language
void translate_to_cat(const char *input, WordMapping *mappings, char *output) {
    char *token;
    char temp_output[MAX_INPUT] = "";
    char *delimiter = " ";
    
    // Tokenize the input based on spaces
    token = strtok(input, delimiter);
    while (token != NULL) {
        int found = 0;

        // Check if the token matches any English word
        for (int i = 0; i < MAX_CAT_WORDS && mappings[i].english[0] != 0; i++) {
            if (strcasecmp(token, mappings[i].english) == 0) {
                strcat(temp_output, mappings[i].cat);
                strcat(temp_output, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(temp_output, token);
            strcat(temp_output, " "); // Keep untranslatable words
        }
        
        token = strtok(NULL, delimiter);
    }

    strcpy(output, temp_output);
}

// Function to translate Cat Language to English
void translate_to_english(const char *input, WordMapping *mappings, char *output) {
    char *token;
    char temp_output[MAX_INPUT] = "";
    char *delimiter = " ";
    
    // Tokenize the input based on spaces
    token = strtok(input, delimiter);
    while (token != NULL) {
        int found = 0;

        // Check if the token matches any Cat Language word
        for (int i = 0; i < MAX_CAT_WORDS && mappings[i].cat[0] != 0; i++) {
            if (strcasecmp(token, mappings[i].cat) == 0) {
                strcat(temp_output, mappings[i].english);
                strcat(temp_output, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(temp_output, token);
            strcat(temp_output, " "); // Keep untranslatable words
        }

        token = strtok(NULL, delimiter);
    }

    strcpy(output, temp_output);
}

// Function to perform the translation based on direction
void perform_translation(const char *input, WordMapping *mappings, int direction) {
    char output[MAX_INPUT];
    
    if (direction == 1) { // English to Cat Language
        translate_to_cat(input, mappings, output);
        printf("Cat Language: %s\n", output);
    } else { // Cat Language to English
        translate_to_english(input, mappings, output);
        printf("English: %s\n", output);
    }
}