//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_INPUT_LENGTH 1000000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_INPUT_LENGTH];
    int num_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *p = strtok(line, ",.!?;:");
        while (p!= NULL) {
            strcpy(word, p);
            p = strtok(NULL, ",.!?;:");

            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words == MAX_INPUT_LENGTH) {
                    printf("Error: too many unique words in input.\n");
                    fclose(input_file);
                    fclose(output_file);
                    return 1;
                }

                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
        }
    }

    fclose(input_file);

    fprintf(output_file, "Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        fprintf(output_file, "%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(output_file);

    return 0;
}