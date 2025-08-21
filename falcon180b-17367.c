//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount counts[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        counts[i].count = 0;
        strcpy(counts[i].word, "");
    }
}

void process_word(char word[], WordCount counts[]) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        length = MAX_WORD_LENGTH;
    }
    strncpy(counts[0].word, word, length);
    counts[0].count++;
}

int main() {
    FILE *input_file;
    char input_buffer[1024];
    char word[MAX_WORD_LENGTH];
    WordCount counts[MAX_WORDS];

    initialize_word_counts(counts);

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(input_buffer, sizeof(input_buffer), input_file)!= NULL) {
        char *token = strtok(input_buffer, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            process_word(word, counts);
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count > 0) {
            printf("%s\t%d\n", counts[i].word, counts[i].count);
        }
    }

    return 0;
}