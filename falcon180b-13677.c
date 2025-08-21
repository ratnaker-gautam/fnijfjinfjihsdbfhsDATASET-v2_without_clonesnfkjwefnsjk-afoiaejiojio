//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[1000];
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, 1000, input_file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int word_length = strlen(word);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: word '%s' is too long\n", word);
                exit(1);
            }
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many unique words in file\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}