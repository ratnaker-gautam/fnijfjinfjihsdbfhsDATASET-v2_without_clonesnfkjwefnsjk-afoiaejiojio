//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word {
    char word[MAX_WORD_LEN];
    int count;
};

int main() {
    FILE *fp;
    char line[100];
    char word[MAX_WORD_LEN];
    struct word words[MAX_WORDS];
    int num_words = 0;
    int i;

    fp = fopen("text_file.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > 0) {
                int found = 0;
                for (i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}