//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *file;
    char ch;
    int word_count = 0;
    int word_length = 0;
    struct word_count words[MAX_WORDS];
    int i, j;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            if (word_length == MAX_WORD_LEN) {
                printf("Error: word is too long.\n");
                exit(1);
            }
            words[word_count].word[word_length++] = tolower(ch);
        } else if (word_length > 0) {
            words[word_count].word[word_length] = '\0';
            if (word_count == MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            word_count++;
            word_length = 0;
        }
    }

    if (word_length > 0) {
        words[word_count].word[word_length] = '\0';
        if (word_count == MAX_WORDS) {
            printf("Error: too many words.\n");
            exit(1);
        }
        word_count++;
    }

    fclose(file);

    printf("Word\tCount\n");
    for (i = 0; i < word_count; i++) {
        for (j = 0; j < strlen(words[i].word); j++) {
            if (isalpha(words[i].word[j])) {
                printf("%c", toupper(words[i].word[j]));
            }
        }
        printf("\t%d\n", words[i].count);
    }

    return 0;
}