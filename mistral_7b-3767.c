//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i]))
            str[i] = tolower(str[i]);
    }
}

int main() {
    FILE *file;
    Word words[MAX_WORDS];
    int num_words = 0;
    char line[1024];

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Could not open input file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        char word[WORD_LENGTH];
        int i = 0;

        toLowerCase(line); // Convert to lowercase
        line[strcspn(line, "\n")] = '\0'; // Remove newline character

        while (i < WORD_LENGTH && line[i] != '\0') {
            word[i] = line[i];
            if (isspace(line[i])) {
                word[i] = '\0'; // Terminate the word
                if (num_words > 0) {
                    int j = 0;
                    while (words[j].count > 0 && strcmp(words[j].word, word) != 0) j++;
                    if (j == num_words) { // Word not found, add a new one
                        strcpy(words[num_words].word, word);
                        words[num_words].count = 1;
                        num_words++;
                    } else { // Word found, increment its count
                        words[j].count++;
                    }
                }
                i = 0;
            }
            i++;
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}