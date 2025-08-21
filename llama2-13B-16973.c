//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024
#define CHAR_COUNT 5

void process_text(char *text) {
    char *words[CHAR_COUNT];
    int i, j, word_count;
    clock_t start, end;

    // Split the text into words
    word_count = split_words(text, words, CHAR_COUNT);

    // Shuffle the words
    shuffle_words(words, word_count);

    // Print the shuffled words
    for (i = 0; i < word_count; i++) {
        printf("%d. %s\n", i + 1, words[i]);
    }
}

// Split the text into words
int split_words(char *text, char *words[], int max_words) {
    int i, j, word_count;

    word_count = 0;
    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i]) && text[i] != ' ' && text[i] != '\n') {
            words[word_count] = text + i;
            word_count++;
            if (word_count >= max_words) {
                break;
            }
        }
    }

    return word_count;
}

// Shuffle the words
void shuffle_words(char *words[], int word_count) {
    int i, j, temp;

    for (i = 0; i < word_count; i++) {
        for (j = i + 1; j < word_count; j++) {
            temp = words[i][0];
            words[i][0] = words[j][0];
            words[j][0] = temp;
        }
    }
}

int main() {
    char text[MAX_LENGTH];

    printf("Enter a text:\n");
    fgets(text, MAX_LENGTH, stdin);

    process_text(text);

    return 0;
}