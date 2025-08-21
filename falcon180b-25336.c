//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct word dictionary[MAX_WORDS];
    int i, j, k, num_words = 0;
    char *p;

    fp = fopen("dictionary.txt", "r");

    if (fp == NULL) {
        printf("Error opening dictionary file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)) {
        p = line;
        while ((i = strlen(p)) > 0) {
            if (isalpha(p[i - 1])) {
                strcpy(word, p);
                word[i - 1] = '\0';
                word[strcspn(word, ".,!?;:\"'")] = '\0';
                for (j = 0; j < num_words; j++) {
                    if (strcmp(dictionary[j].word, word) == 0) {
                        dictionary[j].count++;
                        break;
                    }
                }
                if (j == num_words) {
                    strcpy(dictionary[num_words].word, word);
                    dictionary[num_words].count = 1;
                    num_words++;
                }
            }
            p += i;
        }
    }

    fclose(fp);

    fp = fopen("text.txt", "r");

    if (fp == NULL) {
        printf("Error opening text file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)) {
        p = line;
        while ((i = strlen(p)) > 0) {
            if (isalpha(p[i - 1])) {
                strcpy(word, p);
                word[i - 1] = '\0';
                word[strcspn(word, ".,!?;:\"'")] = '\0';
                for (j = 0; j < num_words; j++) {
                    if (strcmp(dictionary[j].word, word) == 0) {
                        printf("%s (misspelled)\n", word);
                        break;
                    }
                }
                if (j == num_words) {
                    printf("%s\n", word);
                }
            }
            p += i;
        }
    }

    fclose(fp);

    return 0;
}