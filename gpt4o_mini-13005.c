//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store English words and their Cat Language equivalents
typedef struct {
    char english[50];
    char cat[50];
} Translation;

#define MAX_TRANSLATIONS 100

Translation dictionary[MAX_TRANSLATIONS];
int numTranslations = 0;

// Function to add a new translation to the dictionary
void addTranslation(char* english, char* cat) {
    if (numTranslations < MAX_TRANSLATIONS) {
        strcpy(dictionary[numTranslations].english, english);
        strcpy(dictionary[numTranslations].cat, cat);
        numTranslations++;
    } else {
        printf("Translation dictionary is full!\n");
    }
}

// Function to find a translation
char* translateToCat(char* english) {
    for (int i = 0; i < numTranslations; i++) {
        if (strcasecmp(dictionary[i].english, english) == 0) {
            return dictionary[i].cat;
        }
    }
    return "Cat says: Hiss!";
}

// Function to display the menu
void displayMenu() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("1. Add Translation\n");
    printf("2. Translate English to Cat Language\n");
    printf("3. Display Translations\n");
    printf("4. Exit\n");
    printf("Please select an option: ");
}

// Function to display all translations stored
void displayTranslations() {
    printf("Current translations:\n");
    for (int i = 0; i < numTranslations; i++) {
        printf("%s -> %s\n", dictionary[i].english, dictionary[i].cat);
    }
}

int main() {
    int choice;
    char english[50], cat[50];

    // Initial translator presets (for fun)
    addTranslation("hello", "meow");
    addTranslation("food", "nom-nom");
    addTranslation("sleep", "zzz");
    addTranslation("play", "pounce");

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // To consume the newline character left in buffer

        switch (choice) {
            case 1:
                printf("Enter English word: ");
                fgets(english, sizeof(english), stdin);
                english[strcspn(english, "\n")] = 0; // Remove newline character

                printf("Enter Cat Language equivalent: ");
                fgets(cat, sizeof(cat), stdin);
                cat[strcspn(cat, "\n")] = 0; // Remove newline character

                addTranslation(english, cat);
                printf("Translation added!\n");
                break;

            case 2:
                printf("Enter English word to translate: ");
                fgets(english, sizeof(english), stdin);
                english[strcspn(english, "\n")] = 0; // Remove the newline character

                char* translated = translateToCat(english);
                printf("Cat Translation: %s\n", translated);
                break;

            case 3:
                displayTranslations();
                break;

            case 4:
                printf("Exiting the translator. Have a purr-fect day!\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}