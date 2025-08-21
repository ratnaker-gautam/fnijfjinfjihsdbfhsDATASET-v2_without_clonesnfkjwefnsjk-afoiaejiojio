//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64

typedef struct word_count {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    WordCount word_counts[26]; // assuming only lowercase words

    memset(word_counts, 0, sizeof(word_counts));

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 2;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (token[i] >= 'a' && token[i] <= 'z') {
                    token[i] = toupper(token[i]);
                }
            }
            int word_len = strlen(token);
            if (word_len > MAX_WORD_LEN) {
                word_len = MAX_WORD_LEN;
            }
            strncpy(word_counts[token[0] - 'A'].word, token, word_len);
            word_counts[token[0] - 'A'].count++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Word counts:\n");
    for (int i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%c: %s (%d)\n", i + 'a', word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}