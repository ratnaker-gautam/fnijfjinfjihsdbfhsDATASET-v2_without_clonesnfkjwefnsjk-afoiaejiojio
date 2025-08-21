//Falcon-180B DATASET v1.0 Category: Text processing ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, ",.!?;");
        while (token!= NULL) {
            strcpy(word, token);
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > 0) {
                for (i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(word_counts[num_words].word, word);
                    word_counts[num_words].count = 1;
                    num_words++;
                    if (num_words >= MAX_WORDS) {
                        printf("Too many words! Increase MAX_WORDS.\n");
                        exit(1);
                    }
                }
            }
            token = strtok(NULL, ",.!?;");
        }
    }

    fclose(input_file);

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}