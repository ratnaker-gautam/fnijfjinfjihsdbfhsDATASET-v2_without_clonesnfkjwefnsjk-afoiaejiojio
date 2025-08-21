//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words = 0;

void read_file(FILE *fp) {
    char ch;
    int in_word = 0;
    int word_length = 0;

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            in_word = 1;
            word_length++;
        } else if (in_word) {
            in_word = 0;
            strncpy(words[num_words], "", MAX_WORD_LENGTH);
            strncat(words[num_words], &ch, 1);
            num_words++;
        }
    }

    if (in_word) {
        strncpy(words[num_words], "", MAX_WORD_LENGTH);
        strncat(words[num_words], &ch, 1);
        num_words++;
    }
}

void count_words() {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    read_file(fp);
    fclose(fp);

    count_words();

    return 0;
}