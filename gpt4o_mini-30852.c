//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME_MAX 50
#define LOVE_LETTER_MAX 256
#define NUM_LETTERS 5

void writeLoveLetter(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (file != NULL) {
        fprintf(file, "%s\n", content);
        fclose(file);
    } else {
        printf("Alas, could not write the letter: %s\n", filename);
    }
}

void readLoveLetter(const char *filename) {
    char line[LOVE_LETTER_MAX];
    FILE *file = fopen(filename, "r");
    if (file != NULL) {
        printf("Reading letter from: %s\n", filename);
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
    } else {
        printf("Oh cruel fate! The letter is lost: %s\n", filename);
    }
}

void deleteLoveLetter(const char *filename) {
    if (remove(filename) == 0) {
        printf("A letter has been laid to rest: %s\n", filename);
    } else {
        printf("O woe! Could not delete the letter: %s\n", filename);
    }
}

void executeLoveStory() {
    char *letters[NUM_LETTERS] = {
        "Dearest Juliet,\nMy heart is entwined with thine.",
        "Oh Romeo,\nThy love is the sun in my dark world.",
        "Juliet, my love,\nThe nightingale sings our song.",
        "Beloved,\nWhat light through yonder window breaks?",
        "Forlorn, my dear,\nLife without you is like a rose without its bloom."
    };
    
    char filenames[NUM_LETTERS][FILENAME_MAX];

    // Create love letters
    for (int i = 0; i < NUM_LETTERS; i++) {
        snprintf(filenames[i], sizeof(filenames[i]), "letter_%d.txt", i + 1);
        writeLoveLetter(filenames[i], letters[i]);
    }

    // Read love letters
    for (int i = 0; i < NUM_LETTERS; i++) {
        readLoveLetter(filenames[i]);
    }

    printf("\nAs fate would have it, tragedy is near...\n");

    // Deleting letters (simulating tragedy)
    for (int i = 0; i < NUM_LETTERS; i++) {
        deleteLoveLetter(filenames[i]);
    }

    printf("The love letters have vanished into oblivion, as did our star-crossed lovers.\n\n");
}

int main() {
    printf("A Program of Love and Loss\n");
    printf("-----------------------------\n");
    executeLoveStory();
    return 0;
}