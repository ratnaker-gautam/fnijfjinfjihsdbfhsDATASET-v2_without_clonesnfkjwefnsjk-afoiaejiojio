//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

// Structure to hold the Alien Language dictionary
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

Translation dictionary[MAX_TRANSLATIONS];
int translation_count = 0;

// Function prototypes
void load_dictionary(const char *file_name);
void add_translation(const char *english_word, const char *alien_word);
char* translate_to_alien(const char *english_word);
char* translate_to_english(const char *alien_word);
void display_translations();

// Main Function
int main() {
    // Load the dictionary from file
    load_dictionary("alien_dictionary.txt");
    
    char input[MAX_WORD_LENGTH];
    int choice;
    
    do {
        printf("\n--- Alien Language Translator ---\n");
        printf("1. Translate English to Alien\n");
        printf("2. Translate Alien to English\n");
        printf("3. Display Translations\n");
        printf("4. Exit\n");
        printf("Please choose an option: ");
        scanf("%d", &choice);
        getchar();  // consume the newline character
        
        switch (choice) {
            case 1:
                printf("Enter the English word: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0;  // Remove newline
                char *alien_output = translate_to_alien(input);
                if (alien_output) {
                    printf("In Alien Language: %s\n", alien_output);
                } else {
                    printf("Translation not found.\n");
                }
                break;
            case 2:
                printf("Enter the Alien word: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0;  // Remove newline
                char *english_output = translate_to_english(input);
                if (english_output) {
                    printf("In English: %s\n", english_output);
                } else {
                    printf("Translation not found.\n");
                }
                break;
            case 3:
                display_translations();
                break;
            case 4:
                printf("Exiting the program. Farewell, Earthling!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}

// Function to load dictionary from a file
void load_dictionary(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (!file) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }
    
    while (fscanf(file, "%49s %49s", dictionary[translation_count].english, dictionary[translation_count].alien) != EOF) {
        translation_count++;
        if (translation_count >= MAX_TRANSLATIONS) {
            printf("Warning: Dictionary is full. Some translations might be lost.\n");
            break;
        }
    }
    
    fclose(file);
}

// Function to add a translation to the dictionary
void add_translation(const char *english_word, const char *alien_word) {
    if (translation_count < MAX_TRANSLATIONS) {
        strcpy(dictionary[translation_count].english, english_word);
        strcpy(dictionary[translation_count].alien, alien_word);
        translation_count++;
    } else {
        printf("Translation limit reached. Cannot add more translations.\n");
    }
}

// Function to translate an English word to Alien language
char* translate_to_alien(const char *english_word) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(dictionary[i].english, english_word) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL;
}

// Function to translate an Alien word to English language
char* translate_to_english(const char *alien_word) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(dictionary[i].alien, alien_word) == 0) {
            return dictionary[i].english;
        }
    }
    return NULL;
}

// Function to display all translations in the dictionary
void display_translations() {
    printf("\n--- Translation Dictionary ---\n");
    for (int i = 0; i < translation_count; i++) {
        printf("%s -> %s\n", dictionary[i].english, dictionary[i].alien);
    }
}