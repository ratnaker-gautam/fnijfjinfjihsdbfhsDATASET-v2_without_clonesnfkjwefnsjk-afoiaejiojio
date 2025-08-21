//Falcon-180B DATASET v1.0 Category: Educational ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    srand(time(NULL));

    char *words[MAX_WORDS];
    int num_words = 0;
    int total_words = 0;
    WordCount *word_counts = malloc(MAX_WORDS * sizeof(WordCount));

    printf("Welcome to the Word Frequency Analyzer!\n");
    printf("Please enter some text (up to %d words):\n", MAX_WORDS - 1);

    char input_buffer[MAX_WORD_LENGTH];
    while (fgets(input_buffer, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *token = strtok(input_buffer, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Sorry, you've reached the maximum number of words.\n");
                break;
            }
            int word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Sorry, that word is too long.\n");
                break;
            }
            strcpy(words[num_words], token);
            num_words++;
            total_words++;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i], token) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    printf("Thank you for entering your text.\n");
    printf("Here are the word frequencies:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i], word_counts[i].count);
    }

    free(word_counts);
    return 0;
}