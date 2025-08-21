//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[1000];
    word_count_t word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token;
        int word_length;

        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                return 1;
            }

            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, token) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                strcpy(word_counts[num_words].word, token);
                word_counts[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}