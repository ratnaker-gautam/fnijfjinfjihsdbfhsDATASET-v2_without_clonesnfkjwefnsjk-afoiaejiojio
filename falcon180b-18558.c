//Falcon-180B DATASET v1.0 Category: Error handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 256
#define MAX_NUM_WORDS 256

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *word;
    WordCount words[MAX_NUM_WORDS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error: could not open file %s.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        num_words = 0;
        word = strtok(line, " \t\n\r\f\v");

        while (word!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: too many words in line.\n");
                fclose(input_file);
                return 1;
            }

            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Error: word is too long.\n");
                fclose(input_file);
                return 1;
            }

            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                words[num_words].word = strdup(word);
                words[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(input_file);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}