//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    char word[MAX_WORD_LENGTH + 1];
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        // Convert all characters to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Extract words from line
        word[0] = '\0';
        char *ptr = strtok(line, ",.?!;:");
        while (ptr!= NULL) {
            strcat(word, ptr);
            strcat(word, " ");
            ptr = strtok(NULL, ",.?!;:");
        }
        strcat(word, "\0");

        // Check if word is already in hash table
        for (i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }

        // If word is not in hash table, add it
        if (i == num_words) {
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }
    }

    fclose(file);

    // Print words and their frequencies
    printf("Word\t\tFrequency\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}