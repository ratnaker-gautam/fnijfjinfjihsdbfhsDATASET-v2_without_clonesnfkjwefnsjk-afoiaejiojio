//Falcon-180B DATASET v1.0 Category: Text processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char line[1000];
    char *token;
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                exit(1);
            }

            strncpy(words[num_words].word, token, MAX_WORD_LENGTH);
            words[num_words].word[MAX_WORD_LENGTH - 1] = '\0';
            words[num_words].count = 1;
            num_words++;

            token = strtok(NULL, " ");
        }
    }

    fclose(input_file);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}