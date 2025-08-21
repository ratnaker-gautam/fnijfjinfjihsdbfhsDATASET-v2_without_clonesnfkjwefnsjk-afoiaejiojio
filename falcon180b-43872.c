//Falcon-180B DATASET v1.0 Category: Data mining ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char line[1000];
    int line_num = 0;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: could not open input file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        line_num++;
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many unique words\n");
                    exit(1);
                }
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}