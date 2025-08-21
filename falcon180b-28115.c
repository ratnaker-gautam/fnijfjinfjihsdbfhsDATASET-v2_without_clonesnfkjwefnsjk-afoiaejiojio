//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100

typedef struct {
    char english[MAX_WORD_LEN];
    char alien[MAX_WORD_LEN];
} WordPair;

WordPair dictionary[] = {
    {"hello", "qwerty"},
    {"world", "asdfgh"},
    {"hi", "zxcvbn"},
    {"how", "poiuyt"},
    {"are", "mnbvcx"},
    {"you", "lkjhgf"},
    {"doing", "098765"}
};

int num_pairs = sizeof(dictionary)/sizeof(WordPair);

void translate_text(char* text) {
    char* token = strtok(text, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_pairs; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].alien);
                break;
            }
        }
        if (i == num_pairs) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char input[1000];
    while (1) {
        printf("Enter a sentence to translate: ");
        fgets(input, sizeof(input), stdin);
        translate_text(input);
    }
    return 0;
}