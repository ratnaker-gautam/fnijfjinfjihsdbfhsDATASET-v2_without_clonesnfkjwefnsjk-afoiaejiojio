//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct Word {
    char word[WORD_SIZE];
    int count;
} Word;

int main(int argc, char *argv[]) {
    FILE *fp;
    Word word_list[MAX_WORDS];
    int index, i;
    char str[1024];

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    for (index = 0; index < MAX_WORDS; index++) {
        word_list[index].count = 0;
        strcpy(word_list[index].word, "");
    }

    while (fgets(str, sizeof(str), fp)) {
        char *token;
        for (token = strtok(str, " ,.\t\n\r\f"); token != NULL; token = strtok(NULL, " ,.\t\n\r\f")) {
            for (i = 0; i < index; i++) {
                if (strcmp(token, word_list[i].word) == 0) {
                    word_list[i].count++;
                    break;
                }
            }
            if (i == index) {
                strcpy(word_list[index].word, token);
                word_list[index].count = 1;
                index++;
                if (index >= MAX_WORDS) {
                    printf("Error: too many words\n");
                    fclose(fp);
                    return 1;
                }
            }
        }
    }

    fclose(fp);

    printf("Word count:\n");
    for (index = 0; index < index; index++) {
        printf("%s: %d\n", word_list[index].word, word_list[index].count);
    }

    return 0;
}