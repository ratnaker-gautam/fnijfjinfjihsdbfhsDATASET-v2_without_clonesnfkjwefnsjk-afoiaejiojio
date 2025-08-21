//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char line[1024];
    char *token;
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file\n");
        exit(1);
    }

    while (fgets(line, 1024, input_file)!= NULL) {
        token = strtok(line, " \t\r\n\f");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in input file\n");
                exit(1);
            }
            strcpy(words[num_words].word, token);
            words[num_words].count = 1;
            num_words++;
            token = strtok(NULL, " \t\r\n\f");
        }
    }

    fclose(input_file);

    for (i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}