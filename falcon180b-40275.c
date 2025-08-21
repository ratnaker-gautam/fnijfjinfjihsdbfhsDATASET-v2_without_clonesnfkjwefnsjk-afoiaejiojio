//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

struct word {
    char *english;
    char *alien;
};

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *dict;
    char line[100];
    char *word;
    struct word words[MAX_WORDS];
    int num_words = 0;

    dict = fopen("dictionary.txt", "r");
    if (dict == NULL) {
        printf("Error opening dictionary file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), dict)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Dictionary is full.\n");
                exit(1);
            }
            words[num_words].english = strdup(word);
            words[num_words].alien = strdup("");
            num_words++;
            word = strtok(NULL, " ");
        }
    }

    fclose(dict);

    qsort(words, num_words, sizeof(struct word), compare);

    for (int i = 0; i < num_words; i++) {
        printf("%s = %s\n", words[i].english, words[i].alien);
    }

    return 0;
}