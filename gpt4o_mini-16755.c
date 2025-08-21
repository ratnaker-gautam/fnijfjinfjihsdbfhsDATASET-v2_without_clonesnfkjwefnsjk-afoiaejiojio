//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define DICTIONARY_SIZE 256

typedef struct {
    char word[MAX_WORD_LENGTH];
    int code;
} DictionaryEntry;

typedef struct {
    DictionaryEntry entries[DICTIONARY_SIZE];
    int size;
} Dictionary;

// Function to initialize the dictionary
void initDictionary(Dictionary *dict) {
    dict->size = 0;
    for (int i = 0; i < 256; i++) {
        dict->entries[i].code = -1; // Mark unused entries
    }
}

// Function to add word to the dictionary
int addWord(Dictionary *dict, const char *word) {
    if (dict->size < DICTIONARY_SIZE) {
        strncpy(dict->entries[dict->size].word, word, MAX_WORD_LENGTH);
        dict->entries[dict->size].word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
        dict->entries[dict->size].code = dict->size;
        dict->size++;
        return dict->size - 1; // Return code of the newly added word
    }
    return -1; // Dictionary full
}

// Function to find the code for a given word
int findWord(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(dict->entries[i].word, word) == 0) {
            return dict->entries[i].code;
        }
    }
    return -1; // Word not found
}

// Compression function
void compress(const char *input, Dictionary *dict, FILE *output) {
    char currentWord[MAX_WORD_LENGTH];
    int index = 0;

    // Read character by character
    while (*input) {
        if (*input == ' ' || *input == '\n') {
            if (index > 0) {
                currentWord[index] = '\0'; // Terminate current word
                int code = findWord(dict, currentWord);
                if (code == -1) { // Word not found, add to dictionary
                    code = addWord(dict, currentWord);
                }
                if (code != -1) {
                    fprintf(output, "%d ", code);
                }
                index = 0; // Reset for next word
            }
        } else {
            if (index < MAX_WORD_LENGTH - 1) {
                currentWord[index++] = *input; // Collect characters for the current word
            }
        }
        input++;
    }
    if (index > 0) { // Handle last word
        currentWord[index] = '\0';
        int code = findWord(dict, currentWord);
        if (code == -1) {
            code = addWord(dict, currentWord);
        }
        if (code != -1) {
            fprintf(output, "%d ", code);
        }
    }
}

// Decompression function
void decompress(FILE *input, Dictionary *dict) {
    int code;
    while (fscanf(input, "%d", &code) != EOF) {
        if (code >= 0 && code < dict->size) {
            printf("%s ", dict->entries[code].word);
        } else {
            printf("[UNKNOWN CODE %d] ", code); // Unknown code handling
        }
    }
    printf("\n");
}

int main() {
    Dictionary dict;
    initDictionary(&dict);
    
    char inputText[] = "Once upon a time in a land far far away there lived a wise old owl";
    
    FILE *compressedFile = fopen("compressed.txt", "w");
    if (!compressedFile) {
        fprintf(stderr, "Error opening compressed file for writing.\n");
        return 1;
    }

    compress(inputText, &dict, compressedFile);
    fclose(compressedFile);
    
    // Output the dictionary for reference
    printf("Dictionary:\n");
    for (int i = 0; i < dict.size; i++) {
        printf("%d: %s\n", dict.entries[i].code, dict.entries[i].word);
    }

    // Now let's decompress
    printf("Decompressed text:\n");
    FILE *compressedFileRead = fopen("compressed.txt", "r");
    if (!compressedFileRead) {
        fprintf(stderr, "Error opening compressed file for reading.\n");
        return 1;
    }

    decompress(compressedFileRead, &dict);
    fclose(compressedFileRead);

    return 0;
}