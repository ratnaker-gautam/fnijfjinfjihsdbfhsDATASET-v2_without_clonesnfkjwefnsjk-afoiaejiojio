//Falcon-180B DATASET v1.0 Category: Firewall ; Style: random
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>

#define MAX 100

typedef struct {
    char *word;
    int count;
} word_count;

void count_words(char *str, word_count *words, int size) {
    char *token = strtok(str, ",.-?!;:\"'");
    while (token!= NULL) {
        for (int i = 0; i < size; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (strcmp(token, "the") == 0) {
            printf("the count: %d\n", words[0].count);
        }
        token = strtok(NULL, ",.-?!;:\"'");
    }
}

int main() {
    FILE *fp;
    char ch;
    char str[MAX];
    word_count words[5] = {{"hello", 0}, {"world", 0}, {"the", 0}, {"count", 0}, {"is", 0}};
    int i = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            str[i] = ch;
            i++;
        }
    }
    str[i] = '\0';

    count_words(str, words, 5);

    fclose(fp);
    return 0;
}