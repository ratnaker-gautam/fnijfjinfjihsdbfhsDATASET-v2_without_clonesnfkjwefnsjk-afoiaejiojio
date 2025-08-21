//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LOVELIES 100

typedef struct {
    char name[50];
    char message[200];
} LoveLetter;

void initLoveLetters(LoveLetter letters[], int *count) {
    strcpy(letters[0].name, "Juliet");
    strcpy(letters[0].message, "My heart is like a rose, blooming for only you.");
    
    strcpy(letters[1].name, "Cassandra");
    strcpy(letters[1].message, "Every star in the night sky pales in comparison to your beauty.");
    
    strcpy(letters[2].name, "Elena");
    strcpy(letters[2].message, "With every beat of my heart, I long for your touch.");
    
    *count = 3; // Initialized with 3 love letters
}

void displayLoveLetter(LoveLetter letter) {
    printf("To: %s\n", letter.name);
    printf("Message: %s\n\n", letter.message);
}

bool searchLoveLetter(LoveLetter letters[], int count, const char *recipient) {
    for (int i = 0; i < count; i++) {
        if (strcmp(letters[i].name, recipient) == 0) {
            displayLoveLetter(letters[i]);
            return true;
        }
    }
    return false;
}

int main() {
    LoveLetter loveLetters[MAX_LOVELIES];
    int count = 0;

    initLoveLetters(loveLetters, &count);
    
    char searchName[50];
    printf("Enter the name of your beloved to search for their love letter: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = 0; // Remove newline character

    if (!searchLoveLetter(loveLetters, count, searchName)) {
        printf("Oh dear! No letter found for %s.\n", searchName);
    } else {
        printf("Their love letter has been found! Cherish it forever.\n");
    }

    // Adding some romantic touch
    printf("\nAs the sun sets and the moon rises,\n");
    printf("May your heart be filled with love and eternal sighs.\n");
    printf("Cherish the words, and hold them so near,\n");
    printf("For true love's whisper is something to revere.\n");

    return 0;
}