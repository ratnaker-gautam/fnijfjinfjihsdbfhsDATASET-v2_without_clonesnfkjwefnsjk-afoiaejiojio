//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

struct word {
    char *english;
    char *alien;
};

struct word dictionary[] = {
    {"hello", "qweqwe"},
    {"world", "asdasd"},
    {"how", "zxcvz"},
    {"are", "qwerq"},
    {"you", "asdfg"},
    {"doing", "zxcvb"},
    {"today", "qwerty"},
    {"my", "asdf"},
    {"name", "qwer"},
    {"is", "zxcv"},
    {"john", "asdfgh"},
    {"what", "qweasd"},
    {"your", "zxcvb"},
    {"nice", "qwert"},
    {"to", "asdfg"},
    {"meet", "zxcvb"},
    {"you", "qweqwe"},
    {0, 0}
};

int main() {
    char input[1024];
    char *token;
    int i, j;

    printf("Alien Language Translator\n");
    printf("Enter a sentence to translate:\n");
    fgets(input, sizeof(input), stdin);

    token = strtok(input, " ");
    while (token!= NULL) {
        for (i = 0; dictionary[i].english!= NULL; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].alien);
                break;
            }
        }
        if (dictionary[i].english == NULL) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }
    printf("\n");

    return 0;
}