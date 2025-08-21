//Falcon-180B DATASET v1.0 Category: Text processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    int num_words = 0;
    struct word_count words[MAX_WORDS];

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int len = strlen(line);
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                break;
            }

            int word_len = strlen(token);
            if (word_len > MAX_WORD_LENGTH) {
                printf("Word length exceeded maximum limit\n");
                break;
            }

            strcpy(words[num_words].word, token);
            words[num_words].count = 1;
            num_words++;

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}