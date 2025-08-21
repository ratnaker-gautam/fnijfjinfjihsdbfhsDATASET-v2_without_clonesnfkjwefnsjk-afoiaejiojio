//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: rigorous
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

void add_translation(const char *english, const char *alien) {
    if (translation_count < MAX_TRANSLATIONS) {
        strncpy(dictionary[translation_count].english, english, MAX_WORD_LENGTH);
        strncpy(dictionary[translation_count].alien, alien, MAX_WORD_LENGTH);
        translation_count++;
    } else {
        printf("Dictionary is full, cannot add more translations.\n");
    }
}

const char* translate_to_alien(const char *input) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(dictionary[i].english, input) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // Translation not found
}

void translate_sentence(const char *sentence) {
    char *token;
    char sentence_copy[256];
    strncpy(sentence_copy, sentence, 256);
    token = strtok(sentence_copy, " ");
    
    printf("Alien Translation: ");
    while (token != NULL) {
        const char* translation = translate_to_alien(token);
        if (translation) {
            printf("%s ", translation);
        } else {
            printf("%s ", token); // Print the original word if no translation is found
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

void load_dictionary() {
    add_translation("hello", "zora");
    add_translation("world", "glox");
    add_translation("friend", "niblo");
    add_translation("alien", "quarx");
    add_translation("computer", "blarx");
    add_translation("language", "troy");
    add_translation("syntax", "xip");
    add_translation("code", "flox");
    add_translation("translator", "trizz");
    add_translation("system", "kreex");
}

void display_menu() {
    printf("Alien Language Translator\n");
    printf("-------------------------\n");
    printf("1. Translate a sentence\n");
    printf("2. Add a new translation\n");
    printf("3. Exit\n");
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
    char option;
    load_dictionary();

    while (1) {
        display_menu();
        
        printf("Choose an option: ");
        scanf(" %c", &option);
        
        switch (option) {
            case '1': {
                char sentence[256];
                printf("Enter a sentence to translate: ");
                getchar(); // To consume the newline character
                fgets(sentence, sizeof(sentence), stdin);
                sentence[strcspn(sentence, "\n")] = 0; // Remove the newline character
                translate_sentence(sentence);
                break;
            }
            case '2':
                add_new_translation();
                break;
            case '3':
                printf("Exiting the translator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}