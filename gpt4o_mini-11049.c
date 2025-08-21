//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: inquisitive
#include <stdio.h>
#include <string.h>

#define MAX_PHRASES 100
#define MAX_LENGTH 100

typedef struct {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];
} Translation;

Translation dictionary[MAX_PHRASES];
int translation_count = 0;

void initialize_dictionary() {
    // Predefined translations
    strcpy(dictionary[0].english, "Hello");
    strcpy(dictionary[0].alien, "Zorg");

    strcpy(dictionary[1].english, "Goodbye");
    strcpy(dictionary[1].alien, "Voot");

    strcpy(dictionary[2].english, "Thank you");
    strcpy(dictionary[2].alien, "Flob");

    strcpy(dictionary[3].english, "Please");
    strcpy(dictionary[3].alien, "Ned");

    translation_count = 4; // We have added 4 translations so far
}

void translate_phrase(char *input) {
    for (int i = 0; i < translation_count; i++) {
        if (strcmp(input, dictionary[i].english) == 0) {
            printf("Alien translation: %s\n", dictionary[i].alien);
            return;
        }
    }

    printf("Translation not found! Would you like to add a new phrase? (yes/no): ");
    char response[5];
    scanf("%s", response);
    if (strcmp(response, "yes") == 0) {
        if (translation_count < MAX_PHRASES) {
            printf("Enter the alien translation for '%s': ", input);
            scanf("%s", dictionary[translation_count].alien);
            strcpy(dictionary[translation_count].english, input);
            translation_count++;
            printf("New phrase added!\n");
        } else {
            printf("Sorry, translation dictionary is full!\n");
        }
    } else {
        printf("Phrase not added.\n");
    }
}

void print_menu() {
    printf("\nAlien Language Translator\n");
    printf("1. Translate a phrase\n");
    printf("2. View existing translations\n");
    printf("3. Exit\n");
}

void view_translations() {
    printf("\nCurrent Translations:\n");
    for (int i = 0; i < translation_count; i++) {
        printf("%s -> %s\n", dictionary[i].english, dictionary[i].alien);
    }
}

int main() {
    char input[MAX_LENGTH];
    int choice;

    initialize_dictionary();

    do {
        print_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the phrase in English: ");
                scanf("%s", input);
                translate_phrase(input);
                break;
            case 2:
                view_translations();
                break;
            case 3:
                printf("Exiting the translator. Until next time, friend!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 3);

    return 0;
}