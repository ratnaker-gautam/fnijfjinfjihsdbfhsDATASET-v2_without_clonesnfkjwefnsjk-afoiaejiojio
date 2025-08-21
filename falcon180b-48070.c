//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_file(FILE *fp, char *filename) {
    char line[MAX_LINE_LEN];
    char *word;
    WordCount counts[26] = {0};

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (isalpha(word[0])) {
                word[strcspn(word, "0123456789")] = '\0';
                int index = tolower(word[0]) - 'a';
                counts[index].count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    printf("Word counts:\n");
    for (int i = 0; i < 26; i++) {
        if (counts[i].count > 0) {
            printf("%c: %d\n", 'a' + i, counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    read_file(fp, argv[1]);

    fclose(fp);
    return 0;
}