//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_data {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    struct word_data words[MAX_WORDS];
    int num_words = 0;
    int i;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline character
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            }
        }
        if (strlen(line) > 0) {
            int j;
            for (j = 0; j < num_words; j++) {
                if (strcmp(words[j].word, line) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == num_words) {
                strcpy(words[num_words].word, line);
                words[num_words].count = 1;
                num_words++;
            }
        }
    }

    fclose(fp);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}