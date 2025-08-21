//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Struct for each word in the Ebook
typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

// Struct for the Ebook
typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Ebook;

// Function to initialize the Ebook
void initEbook(Ebook* ebook) {
    ebook->numWords = 0;
}

// Function to read the Ebook from a file
void readEbook(Ebook* ebook, FILE* file) {
    char line[MAX_WORD_LENGTH];
    char* word;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';
        // Split line into words
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Convert word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            // Add word to Ebook
            if (ebook->numWords < MAX_WORDS) {
                strcpy(ebook->words[ebook->numWords].word, word);
                ebook->words[ebook->numWords].length = strlen(word);
                ebook->numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

// Function to print the Ebook
void printEbook(Ebook* ebook) {
    for (int i = 0; i < ebook->numWords; i++) {
        printf("%s\n", ebook->words[i].word);
    }
}

int main() {
    // Initialize Ebook
    Ebook ebook;
    initEbook(&ebook);

    // Read Ebook from file
    FILE* file = fopen("ebook.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    readEbook(&ebook, file);
    fclose(file);

    // Print Ebook
    printEbook(&ebook);

    return 0;
}