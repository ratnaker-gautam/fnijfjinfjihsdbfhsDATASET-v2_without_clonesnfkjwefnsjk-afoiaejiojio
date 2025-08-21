//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_TRANSLATIONS 500

typedef struct {
    char english[MAX_WORD_LENGTH];
    char cat_lang[MAX_WORD_LENGTH];
} Translation;

typedef struct {
    Translation translations[MAX_TRANSLATIONS];
    int count;
} Dictionary;

// Function declarations
void initialize_dictionary(Dictionary *dict);
void add_translation(Dictionary *dict, const char *english, const char *cat_lang);
const char* translate_to_cat(Dictionary *dict, const char *english_word);
void load_dictionary(Dictionary *dict, const char *filename);
void save_dictionary(Dictionary *dict, const char *filename);
void display_dictionary(Dictionary *dict);
void interact(Dictionary *dict);

int main() {
    Dictionary dict;
    initialize_dictionary(&dict);

    // Load existing translations from file
    load_dictionary(&dict, "translations.txt");

    // Main interaction loop
    interact(&dict);

    // Save translations before exiting
    save_dictionary(&dict, "translations.txt");
    return 0;
}

void initialize_dictionary(Dictionary *dict) {
    dict->count = 0;
}

// Function to add a new translation to the dictionary
void add_translation(Dictionary *dict, const char *english, const char *cat_lang) {
    if (dict->count < MAX_TRANSLATIONS) {
        strncpy(dict->translations[dict->count].english, english, MAX_WORD_LENGTH);
        strncpy(dict->translations[dict->count].cat_lang, cat_lang, MAX_WORD_LENGTH);
        dict->count++;
    } else {
        printf("Dictionary is full, cannot add more translations.\n");
    }
}

// Function to translate an English word to Cat Language
const char* translate_to_cat(Dictionary *dict, const char *english_word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->translations[i].english, english_word) == 0) {
            return dict->translations[i].cat_lang;
        }
    }
    return "No translation found.";
}

// Function to load dictionary entries from a file
void load_dictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        char english[MAX_WORD_LENGTH];
        char cat_lang[MAX_WORD_LENGTH];
        while (fscanf(file, "%s %s", english, cat_lang) == 2) {
            add_translation(dict, english, cat_lang);
        }
        fclose(file);
    } else {
        printf("No existing translation file found. Starting with an empty dictionary.\n");
    }
}

// Function to save the current dictionary to a file
void save_dictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        for (int i = 0; i < dict->count; i++) {
            fprintf(file, "%s %s\n", dict->translations[i].english, dict->translations[i].cat_lang);
        }
        fclose(file);
    } else {
        printf("Error saving the dictionary to the file.\n");
    }
}

// Function to display all translations in the dictionary
void display_dictionary(Dictionary *dict) {
    printf("Current Translations in the Dictionary:\n");
    for (int i = 0; i < dict->count; i++) {
        printf("%s => %s\n", dict->translations[i].english, dict->translations[i].cat_lang);
    }
}

// Function to interact with the user
void interact(Dictionary *dict) {
    char english_word[MAX_WORD_LENGTH];
    char cat_lang_word[MAX_WORD_LENGTH];
    int option;

    while (1) {
        printf("\nCat Language Translator:\n");
        printf("1. Translate to Cat Language\n");
        printf("2. Add new translation\n");
        printf("3. Display all translations\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter the English word to translate: ");
                scanf("%s", english_word);
                printf("Cat Language: %s\n", translate_to_cat(dict, english_word));
                break;
            case 2:
                printf("Enter the English word: ");
                scanf("%s", english_word);
                printf("Enter the Cat Language translation: ");
                scanf("%s", cat_lang_word);
                add_translation(dict, english_word, cat_lang_word);
                printf("Translation added.\n");
                break;
            case 3:
                display_dictionary(dict);
                break;
            case 4:
                return;
            default:
                printf("Invalid option, please try again.\n");
        }
    }
}