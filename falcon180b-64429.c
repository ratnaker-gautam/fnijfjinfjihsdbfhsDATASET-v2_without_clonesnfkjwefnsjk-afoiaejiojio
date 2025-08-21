//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    char input_text[10000];
    char word[MAX_WORD_LENGTH];
    WordCount word_count[MAX_WORDS];
    int num_words = 0;
    int i;

    printf("Enter a string of text: ");
    fgets(input_text, sizeof(input_text), stdin);

    // Remove any leading/trailing whitespace
    input_text[strcspn(input_text, "\n")] = '\0';
    input_text[strspn(input_text, " ")] = '\0';

    // Tokenize the input text into words
    char *token = strtok(input_text, " ");
    while (token!= NULL && num_words < MAX_WORDS) {
        strcpy(word_count[num_words].word, token);
        word_count[num_words].count = 1;
        num_words++;
        token = strtok(NULL, " ");
    }

    // Sort the words alphabetically
    for (i = 0; i < num_words - 1; i++) {
        int j;
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(word_count[i].word, word_count[j].word) > 0) {
                WordCount temp = word_count[i];
                word_count[i] = word_count[j];
                word_count[j] = temp;
            }
        }
    }

    // Print the sorted word count
    printf("Sorted word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_count[i].word, word_count[i].count);
    }

    return 0;
}