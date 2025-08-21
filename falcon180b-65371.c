//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 50

struct word {
    char *word;
    int count;
};

int main(int argc, char *argv[]) {
    char input[1000];
    char *token;
    struct word words[MAX_WORDS];
    int num_words = 0;
    int i, j;
    char delimiters[] = ",.?!;:";
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    printf("Enter a sentence: ");
    fgets(input, sizeof(input), stdin);

    token = strtok(input, delimiters);
    while (token!= NULL) {
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Too many unique words. Exiting.\n");
                exit(1);
            }
            words[num_words].word = strdup(token);
            words[num_words].count = 1;
            num_words++;
        }
        token = strtok(NULL, delimiters);
    }

    printf("Original sentence: %s\n", input);

    for (i = 0; i < num_words; i++) {
        for (j = 0; j < words[i].count; j++) {
            printf("%s ", words[i].word);
        }
    }

    printf("\n");

    return 0;
}