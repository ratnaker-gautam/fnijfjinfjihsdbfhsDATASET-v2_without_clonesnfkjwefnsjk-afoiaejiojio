//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LEN 80
#define MAX_WORD_LEN 20
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *input_file, *output_file;
    char line[MAX_LINE_LEN];
    WordCount word_counts[MAX_WORD_COUNT];
    int num_words = 0;
    int i, j;

    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, input_file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORD_COUNT) {
                    printf("Error: too many unique words.\n");
                    fclose(input_file);
                    fclose(output_file);
                    return 1;
                }
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fprintf(output_file, "Word Counts:\n");
    for (i = 0; i < num_words; i++) {
        fprintf(output_file, "%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}