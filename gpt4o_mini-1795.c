//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_TRANSLATIONS 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

Translation dictionary[MAX_TRANSLATIONS];
int translation_count = 0;

void add_translation(const char* english, const char* alien) {
    if (translation_count < MAX_TRANSLATIONS) {
        strncpy(dictionary[translation_count].english, english, MAX_WORD_LENGTH);
        strncpy(dictionary[translation_count].alien, alien, MAX_WORD_LENGTH);
        translation_count++;
    } else {
        printf("Translation dictionary is full!\n");
    }
}

char* translate_to_alien(const char* english) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(english, dictionary[i].english) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // No translation found
}

void display_translation(const char* english) {
    char* alien = translate_to_alien(english);
    if (alien != NULL) {
        printf("The alien word for '%s' is '%s'.\n", english, alien);
    } else {
        printf("No alien translation found for '%s'.\n", english);
    }
}

void initialize_dictionary() {
    add_translation("hello", "zotak");
    add_translation("friend", "galko");
    add_translation("peace", "nalla");
    add_translation("star", "vortan");
    add_translation("water", "keli");
    add_translation("love", "srela");
    add_translation("earth", "harka");
    add_translation("moon", "talu");
    add_translation("light", "nazik");
    add_translation("wisdom", "zirka");
}

void display_menu() {
    printf("========================================\n");
    printf("       Alien Language Translator       \n");
    printf("========================================\n");
    printf("1. Translate a word\n");
    printf("2. Add a new translation\n");
    printf("3. Exit\n");
    printf("Please select an option: ");
}

void add_new_translation() {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];

    printf("Enter the English word: ");
    scanf("%s", english);
    printf("Enter the Alien translation: ");
    scanf("%s", alien);
    
    add_translation(english, alien);
    printf("Translation added successfully!\n");
}

int main() {
    initialize_dictionary();
    
    while (1) {
        int choice;
        display_menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                char english[MAX_WORD_LENGTH];
                printf("Enter the English word to be translated: ");
                scanf("%s", english);
                display_translation(english);
                break;
            }
            case 2: {
                add_new_translation();
                break;
            }
            case 3:
                printf("Thank you for using the Alien Language Translator! Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
        printf("\n");
    }
    return 0;
}