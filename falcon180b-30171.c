//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 64
#define MAX_SENTENCE_LEN 256

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char sentence[MAX_SENTENCE_LEN];
    char word[MAX_WORD_LEN];
    WordCount word_counts[26] = {0};

    while (fgets(sentence, MAX_SENTENCE_LEN, fp)!= NULL) {
        char *p = strtok(sentence, ",.?!;:");
        while (p!= NULL) {
            if (isalpha(p[0])) {
                p[0] = tolower(p[0]);
                strcpy(word, p);
                int len = strlen(word);
                if (len > 0 && len <= MAX_WORD_LEN) {
                    word_counts[(int)word[0] - 97].count++;
                }
            }
            p = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (int i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%c\t%d\n", (char)(i + 97), word_counts[i].count);
        }
    }

    return 0;
}