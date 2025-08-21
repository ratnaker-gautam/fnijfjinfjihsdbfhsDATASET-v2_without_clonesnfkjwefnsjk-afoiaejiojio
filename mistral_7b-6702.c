//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100
#define KEYWORDS_NUM 10

typedef struct {
    char keyword[MAX_LEN];
    int code;
} Keywords;

Keywords keywords[KEYWORDS_NUM] = {
    {"print", 1},
    {"int", 2},
    {"float", 3},
    {"char", 4},
    {"if", 5},
    {"else", 6},
    {"while", 7},
    {"for", 8},
    {"return", 9},
    {"void", 10}
};

int main(int argc, char **argv) {
    char sentence[MAX_LEN];
    char *token;
    char temp[MAX_LEN];
    int i, j, flag;

    printf("Enter English sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = '\0';

    token = strtok(sentence, " ");
    i = 0;
    while (token != NULL) {
        strcpy(temp, token);
        for (j = 0; j < KEYWORDS_NUM; j++) {
            if (strcmp(keywords[j].keyword, token) == 0) {
                printf("%d ", keywords[j].code);
                flag = 1;
                break;
            }
        }
        if (flag == 0) {
            printf("X%d ", i++);
        }
        flag = 0;
        token = strtok(NULL, " ");
    }

    printf("\b\n");
    return 0;
}