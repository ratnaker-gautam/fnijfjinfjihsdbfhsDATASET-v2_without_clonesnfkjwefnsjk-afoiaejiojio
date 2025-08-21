//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct {
    char *english;
    char *cat;
} word_t;

word_t words[] = {
    {"hello", "meow"},
    {"world", "purr"},
    {"how", "mew"},
    {"are", "miau"},
    {"you", "nyan"},
    {"doing", "meow"},
    {"today", "purr"},
    {"i", "nyan"},
    {"am", "mew"},
    {"fine", "meow"},
    {"thank", "purr"},
    {"you", "nyan"},
};

int main() {
    char input[100];
    char *token;
    int i, j;

    printf("Enter a sentence in English: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character

    token = strtok(input, " ");
    while (token!= NULL) {
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }
        if (i == MAX_WORDS) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }

    printf("\n");
    return 0;
}