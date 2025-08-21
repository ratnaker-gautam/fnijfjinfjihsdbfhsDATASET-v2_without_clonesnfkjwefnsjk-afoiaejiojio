//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct word {
    char *english;
    char *cat;
} Word;

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    Word words[MAX_WORDS];
    int num_words = 0;

    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, input_file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].english) == 0) {
                    fprintf(output_file, "%s ", words[i].cat);
                    break;
                }
            }
            if (i == num_words) {
                words[num_words].english = strdup(word);
                words[num_words].cat = "MIAO";
                num_words++;
                if (num_words == MAX_WORDS) {
                    printf("Maximum number of words reached\n");
                    fclose(input_file);
                    fclose(output_file);
                    return 1;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}