//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_DEPTH 10
#define MAX_LEN 100

char alien[MAX_LEN][MAX_DEPTH];
int depth = 0;

void translate(char english[], int len, int level) {
    if (len <= 0 || level > MAX_DEPTH) {
        return;
    }

    char c = toupper(english[len - 1]);
    int i;

    for (i = 0; i < depth; i++) {
        if (alien[i][level] == c) {
            printf("%s", alien[i]);
            translate(english, len - (level + 1), level + 1);
            return;
        }
    }

    printf("Unknown symbol %c at position %d\n", c, len);
}

void init_alien() {
    strcpy(alien[0], "\\/\\/");
    strcpy(alien[1], "/_/\\_");
    strcpy(alien[2], "o0o");
    strcpy(alien[3], "eee");
    strcpy(alien[4], "rro");
    strcpy(alien[5], "lll");
    strcpy(alien[6], "sss");
    strcpy(alien[7], "ttt");
    strcpy(alien[8], "vvv");
    strcpy(alien[9], "zzz");
    depth = 10;
}

int main() {
    char english[MAX_LEN];

    init_alien();

    printf("Enter English phrase: ");
    fgets(english, MAX_LEN, stdin);
    english[strlen(english) - 1] = '\0';

    translate(english, strlen(english), 0);

    return 0;
}