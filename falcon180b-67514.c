//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    char text[1000000];
    char word[MAX_WORD_LENGTH];
    char *p;
    int word_count = 0;
    Word words[MAX_WORDS];
    int i, j;

    printf("Enter the text to spell check:\n");
    fgets(text, sizeof(text), stdin);

    // Remove newline character from end of text
    p = strrchr(text, '\n');
    if (p!= NULL) {
        *p = '\0';
    }

    // Split text into words
    p = strtok(text, " \t\n\r\f\v.,;:!? ");
    while (p!= NULL) {
        strcpy(word, p);
        word[strcspn(word, "0123456789")] = '\0'; // Remove numbers from end of word
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = tolower(word[i]); // Convert non-alphabetic characters to lowercase
            }
        }
        for (i = 0; i < word_count; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == word_count) {
            if (word_count >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strcpy(words[word_count].word, word);
            words[word_count].count = 1;
            word_count++;
        }
        p = strtok(NULL, " \t\n\r\f\v.,;:!? ");
    }

    // Spell check
    for (i = 0; i < word_count; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].word, words[i].count);
        } else {
            printf("%s: 1\n", words[i].word);
        }
    }

    return 0;
}