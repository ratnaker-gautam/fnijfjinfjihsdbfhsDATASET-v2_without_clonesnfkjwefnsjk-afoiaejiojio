//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

void read_file(FILE* file, struct word words[]);
void build_index(struct word words[]);
void print_index(struct word words[]);

int main() {
    FILE* file;
    struct word words[MAX_WORDS];

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    read_file(file, words);
    fclose(file);

    build_index(words);
    print_index(words);

    return 0;
}

void read_file(FILE* file, struct word words[]) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            words[i].word[0] = tolower(ch);
            words[i].word[1] = '\0';
            i++;
        }
    }
}

void build_index(struct word words[]) {
    int i, j;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].frequency = 0;
    }

    for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        for (j = i + 1; j < MAX_WORDS && words[j].word[0]!= '\0'; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].frequency++;
            }
        }
    }
}

void print_index(struct word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}