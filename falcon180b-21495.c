//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int length;
} Word;

void generate_art(char *text, int max_width) {
    int i, j, k, word_count = 0, line_count = 0, current_word_length = 0;
    char *word;
    Word *words;
    int max_word_length = MAX_WORD_LENGTH;
    int max_line_length = max_width - 2;

    // Allocate memory for words
    words = malloc(sizeof(Word) * 100);
    if (!words) {
        printf("Error: Unable to allocate memory for words.\n");
        exit(1);
    }

    // Read in words from text
    while ((word = strtok(text, " \n\r\t\f\v"))!= NULL) {
        if (word_count >= 100) {
            printf("Error: Too many words in input.\n");
            exit(1);
        }
        words[word_count].word = strdup(word);
        words[word_count].length = strlen(word);
        word_count++;
    }

    // Generate ASCII art
    for (i = 0; i < word_count; i++) {
        current_word_length = words[i].length;
        if (current_word_length > max_line_length) {
            printf("Error: Word \"%s\" is too long.\n", words[i].word);
            exit(1);
        }
        for (j = 0; j < current_word_length; j++) {
            printf("%c", words[i].word[j]);
        }
        for (k = current_word_length; k < max_line_length; k++) {
            printf(" ");
        }
        printf("\n");
        line_count++;
        if (line_count >= max_word_length) {
            break;
        }
    }

    // Free memory
    for (i = 0; i < word_count; i++) {
        free(words[i].word);
    }
    free(words);
}

int main() {
    char text[1000];
    printf("Enter some text: ");
    fgets(text, sizeof(text), stdin);
    generate_art(text, 80);
    return 0;
}