//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

struct Word {
    char word[MAX_WORDS];
    int count;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    char line[1024];
    struct Word words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v,.?!;:\"'");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Too many words in input file\n");
                    exit(1);
                }
                strncpy(words[num_words].word, word, sizeof(words[num_words].word));
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\n\r\f\v,.?!;:\"'");
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}