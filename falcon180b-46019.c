//Falcon-180B DATASET v1.0 Category: Text processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    char *word;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(2);
    }

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        word = strtok(line, " \t\n\r\f");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words\n");
                exit(3);
            }
            strcpy(word_counts[num_words].word, word);
            num_words++;
            word = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(input_file);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}