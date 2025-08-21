//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000 // Maximum number of words to store
#define MAX_WORD_LEN 100 // Maximum length of a word

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

char input_string[1000000]; // Maximum size of input string
int num_words = 0;
WordCount words[MAX_WORDS];

char* get_word(char* str) {
    char* word = strtok(str, " \t\n\r\f\v,.?!;:\"'()[]{}<>");
    while (word!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: Maximum number of words exceeded.\n");
            exit(1);
        }
        strcpy(words[num_words].word, word);
        words[num_words].count = 1;
        num_words++;
        word = strtok(NULL, " \t\n\r\f\v,.?!;:\"'()[]{}<>");
    }
    return NULL;
}

void count_words() {
    char* word = get_word(input_string);
    while (word!= NULL) {
        for (int i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }
        word = get_word(NULL);
    }
}

void print_word_counts() {
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    printf("Enter a string to count words:\n");
    fgets(input_string, 1000000, stdin);
    count_words();
    print_word_counts();
    return 0;
}