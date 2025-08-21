//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000
#define SPAM_THRESHOLD 0.8

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char buffer[MAX_WORD_LENGTH];
    char *word;
    WordCount *word_counts = malloc(MAX_WORDS * sizeof(WordCount));
    int num_words = 0;

    while (fgets(buffer, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(buffer, " \n\r\t.,!?;:");
        while (word!= NULL) {
            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Warning: Word '%s' is too long.\n", word);
            } else {
                int i;
                for (i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(word_counts[num_words].word, word);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }
            word = strtok(NULL, " \n\r\t.,!?;:");
        }
    }

    fclose(file);

    int total_words = num_words;
    int spam_words = 0;

    printf("Total words: %d\n", total_words);

    for (int i = 0; i < num_words; i++) {
        if (word_counts[i].count >= (total_words * SPAM_THRESHOLD)) {
            printf("Spam word: %s (count: %d)\n", word_counts[i].word, word_counts[i].count);
            spam_words++;
        }
    }

    if (spam_words > 0) {
        printf("This message may be spam.\n");
    } else {
        printf("This message is not likely spam.\n");
    }

    free(word_counts);
    return 0;
}