//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

struct word {
    char text[WORD_LENGTH];
    int frequency;
};

int main() {
    FILE *fp = fopen("ebook.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    struct word words[MAX_WORDS];
    int num_words = 0;

    char line[WORD_LENGTH];
    while (fgets(line, WORD_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].text, token) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == num_words) {
                words[num_words].frequency = 1;
                strcpy(words[num_words].text, token);
                num_words++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(fp);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].text, words[i].frequency);
    }

    return 0;
}