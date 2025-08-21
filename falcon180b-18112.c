//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORDS 10

typedef struct {
    char* word;
    int length;
} Word;

void print_words(Word* words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

int main() {
    char input[MAX_LINE_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;

    printf("Enter a post-apocalyptic message:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Split input into words
    char* token = strtok(input, " ");
    while (token!= NULL && num_words < MAX_WORDS) {
        words[num_words].word = token;
        words[num_words].length = strlen(token);
        num_words++;
        token = strtok(NULL, " ");
    }

    // Sort words by length
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[i].length > words[j].length) {
                Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print sorted words
    printf("Sorted words:\n");
    print_words(words, num_words);

    return 0;
}