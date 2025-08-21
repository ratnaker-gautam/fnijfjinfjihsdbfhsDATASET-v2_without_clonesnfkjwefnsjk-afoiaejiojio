//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_TOKEN_LEN];
    char *token;
    WordCount word_counts[MAX_TOKENS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, input_file)!= NULL) {
        token = strtok(line, " \t\n\r\f\v,.?!;:");

        while (token!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, token) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words == MAX_TOKENS) {
                    printf("Maximum number of words reached\n");
                    exit(1);
                }

                word_counts[num_words].word = strdup(token);
                word_counts[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    fclose(input_file);

    printf("Word\t\tCount\n");

    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}