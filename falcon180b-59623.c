//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100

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
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    int num_words = 0;
    WordCount word_counts[MAX_NUM_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    while (fgets(line, sizeof(line), file)!= NULL) {
        int word_start = 0;
        while (word_start < strlen(line)) {
            char c = tolower(line[word_start]);
            if (isalpha(c)) {
                int word_length = 0;
                while (word_start + word_length < strlen(line) && isalpha(line[word_start + word_length])) {
                    word_length++;
                }
                if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
                    strncpy(word_counts[num_words].word, line + word_start, word_length);
                    word_counts[num_words].word[word_length] = '\0';
                    word_counts[num_words].count++;
                    num_words++;
                }
                word_start += word_length;
            } else {
                word_start++;
            }
        }
    }

    fclose(file);

    printf("Total number of words: %d\n", num_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}