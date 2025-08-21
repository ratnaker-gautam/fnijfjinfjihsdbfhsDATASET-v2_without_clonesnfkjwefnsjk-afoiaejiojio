//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *input_file;
    char line[1000];
    char word[MAX_WORD_LEN];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i, j;
    
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words.\n");
                exit(1);
            }
            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;
            num_words++;
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(input_file);

    for (i = 0; i < num_words; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(word_counts[i].word, word_counts[j].word) == 0) {
                word_counts[i].count += word_counts[j].count;
                word_counts[j].count = 0;
            }
        }
    }

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        if (word_counts[i].count > 0) {
            printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}