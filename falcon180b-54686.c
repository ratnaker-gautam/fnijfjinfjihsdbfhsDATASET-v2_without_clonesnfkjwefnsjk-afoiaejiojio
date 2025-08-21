//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

bool is_word(char c) {
    if (isalpha(c)) {
        return true;
    } else {
        return false;
    }
}

void add_word(char* str) {
    int i, j, k;
    char word[MAX_WORD_LENGTH];
    strcpy(word, str);
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            word[i] = '\0';
        }
    }
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].frequency = 1;
    num_words++;
}

void sort_words() {
    int i, j;
    word_t temp;
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (words[j].frequency > words[i].frequency) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_words() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char line[1000];
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (is_word(line[i])) {
                add_word(line);
            }
        }
    }
    sort_words();
    print_words();
    return 0;
}