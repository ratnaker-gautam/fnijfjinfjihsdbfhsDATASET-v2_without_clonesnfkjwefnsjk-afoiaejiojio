//Falcon-180B DATASET v1.0 Category: File handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency word_frequency[MAX_WORDS];
    int num_words = 0;
    int i = 0;
    int j = 0;

    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strcat(word, tolower(line[i]));
            } else {
                if (strlen(word) > 0) {
                    num_words++;
                    if (num_words > MAX_WORDS) {
                        break;
                    }
                    word_frequency[num_words - 1].word = strdup(word);
                    word_frequency[num_words - 1].frequency = 1;
                    word[0] = '\0';
                }
            }
        }
    }

    for (i = 0; i < num_words; i++) {
        fprintf(output_file, "%s: %d\n", word_frequency[i].word, word_frequency[i].frequency);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}