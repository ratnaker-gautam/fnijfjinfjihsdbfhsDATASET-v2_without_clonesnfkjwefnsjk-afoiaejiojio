//Falcon-180B DATASET v1.0 Category: Text processing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 80
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *token;
    int num_words = 0;
    struct word_count words[MAX_NUM_WORDS];

    // Open input file for reading
    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    // Read in lines and count words
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        num_words = 0;
        token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: too many words on line\n");
                exit(1);
            }
            strcpy(words[num_words].word, token);
            words[num_words].count = 1;
            num_words++;
            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    // Print word counts
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(input_file);

    return 0;
}