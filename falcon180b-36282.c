//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word {
    char text[MAX_WORD_LEN];
    int count;
};

void init_words(struct word *words) {
    FILE *fp;
    char line[MAX_WORD_LEN];
    int i = 0;

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        strcpy(words[i].text, line);
        words[i].count = 1;
        i++;
    }

    fclose(fp);
}

void generate_text(struct word *words, int num_words, char *output) {
    int i, j, k;
    char *p;

    p = output;
    for (i = 0; i < num_words; i++) {
        j = rand() % num_words;
        k = rand() % MAX_WORD_LEN;

        while (k < strlen(words[j].text)) {
            if (isspace(words[j].text[k])) {
                k++;
            } else {
                break;
            }
        }

        strncpy(p, words[j].text + k, MAX_WORD_LEN - k);
        p += strlen(words[j].text + k);
    }

    *p = '\0';
}

int main() {
    char output[MAX_WORDS * MAX_WORD_LEN];
    struct word words[MAX_WORDS];
    int num_words, i;
    time_t seed;

    srand(time(&seed));
    num_words = rand() % MAX_WORDS + 1;

    init_words(words);

    generate_text(words, num_words, output);

    printf("Generated text:\n%s\n", output);

    return 0;
}