//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 256
#define MAX_TRANSLATIONS 100

typedef struct {
    char *english;
    char *alien;
} Translation;

Translation translations[MAX_TRANSLATIONS];
int translationCount = 0;

// Function Prototypes
void loadTranslations(const char *filename);
void translateToAlien(const char *input);
void translateToEnglish(const char *input);
void addTranslation(const char *english, const char *alien);
void displayMenu();
void performTranslation();

int main() {
    const char *filename = "translations.txt";
    loadTranslations(filename);

    while (1) {
        displayMenu();
        performTranslation();
    }

    return 0;
}

void loadTranslations(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open translations file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_INPUT_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *english = strtok(line, "=");
        char *alien = strtok(NULL, "\n");
        if (english && alien) {
            addTranslation(english, alien);
        }
    }
    fclose(file);
}

void addTranslation(const char *english, const char *alien) {
    if (translationCount < MAX_TRANSLATIONS) {
        translations[translationCount].english = strdup(english);
        translations[translationCount].alien = strdup(alien);
        translationCount++;
    } else {
        printf("Translation limit reached. Cannot add more translations.\n");
    }
}

void translateToAlien(const char *input) {
    for (int i = 0; i < translationCount; i++) {
        if (strcasecmp(translations[i].english, input) == 0) {
            printf("Alien Translation: %s\n", translations[i].alien);
            return;
        }
    }
    printf("No translation found for '%s'.\n", input);
}

void translateToEnglish(const char *input) {
    for (int i = 0; i < translationCount; i++) {
        if (strcasecmp(translations[i].alien, input) == 0) {
            printf("English Translation: %s\n", translations[i].english);
            return;
        }
    }
    printf("No translation found for '%s'.\n", input);
}

void displayMenu() {
    printf("\n=== Alien Language Translator ===\n");
    printf("1. Translate English to Alien\n");
    printf("2. Translate Alien to English\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

void performTranslation() {
    int choice;
    char input[MAX_INPUT_LENGTH];

    scanf("%d", &choice);
    getchar(); // Clear newline character

    switch (choice) {
        case 1:
            printf("Enter English text: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline
            translateToAlien(input);
            break;
        case 2:
            printf("Enter Alien text: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline
            translateToEnglish(input);
            break;
        case 3:
            printf("Exiting the program.\n");
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
    }
}