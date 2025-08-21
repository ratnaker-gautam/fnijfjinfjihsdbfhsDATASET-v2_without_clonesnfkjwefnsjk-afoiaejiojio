//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char text[MAX_WORD_LENGTH];
    int frequency;
};

void read_file(FILE *file, struct word words[MAX_WORDS]) {
    char line[MAX_WORD_LENGTH + 1];
    char *word;
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                break;
            }
            strcpy(words[i].text, word);
            words[i].frequency = 1;
            i++;
            word = strtok(NULL, ",.?!;:\"'");
        }
    }
}

void sort_words(struct word words[MAX_WORDS]) {
    int i, j;
    struct word temp;

    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (words[i].frequency < words[j].frequency) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_word_counts(struct word words[MAX_WORDS]) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("%s: %d\n", words[i].text, words[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct word words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    read_file(file, words);
    sort_words(words);
    print_word_counts(words);

    fclose(file);
    return 0;
}