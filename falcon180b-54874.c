//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: funny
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

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[1000];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int word_count = 0;
        struct word_count words[MAX_WORDS];
        memset(words, 0, sizeof(words));

        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < word_count; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == word_count) {
                if (word_count >= MAX_WORDS) {
                    printf("Error: too many unique words\n");
                    fclose(fp);
                    return 1;
                }

                strcpy(words[word_count].word, token);
                words[word_count].count = 1;
                word_count++;
            }

            token = strtok(NULL, ",.?!;:");
        }

        for (int i = 0; i < word_count; i++) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(fp);
    return 0;
}