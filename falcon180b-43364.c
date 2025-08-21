//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char input_line[MAX_WORD_LENGTH];
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(input_line, MAX_WORD_LENGTH, input_file)!= NULL) {
        char *word = strtok(input_line, ",.?!;:");

        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many words\n");
                    fclose(input_file);
                    return 1;
                }

                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}