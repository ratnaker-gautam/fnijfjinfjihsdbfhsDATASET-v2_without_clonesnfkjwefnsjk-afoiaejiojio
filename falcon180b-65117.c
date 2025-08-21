//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 80
#define MAX_NUM_WORDS 1000

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct Word *word_list;
int num_words;

void init_word_list(void) {
    word_list = malloc(MAX_NUM_WORDS * sizeof(struct Word));
    if (word_list == NULL) {
        printf("Error: Could not allocate memory for word list.\n");
        exit(1);
    }
    num_words = 0;
}

void add_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word_list[i].word, word) == 0) {
            word_list[i].count++;
            return;
        }
    }
    if (num_words >= MAX_NUM_WORDS) {
        printf("Error: Word list is full.\n");
        exit(1);
    }
    strcpy(word_list[num_words].word, word);
    word_list[num_words].count = 1;
    num_words++;
}

void print_word_list(void) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_list[i].word, word_list[i].count);
    }
}

void main(void) {
    char line[1000];
    char word[MAX_WORD_LENGTH];
    char *p;
    int i;
    int word_length;

    init_word_list();

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        p = line;
        while ((word_length = strcspn(p, " \t\n\r\f\v")) > 0) {
            strncpy(word, p, word_length);
            word[word_length] = '\0';
            add_word(word);
            p += word_length;
        }
    }

    print_word_list();

    exit(0);
}