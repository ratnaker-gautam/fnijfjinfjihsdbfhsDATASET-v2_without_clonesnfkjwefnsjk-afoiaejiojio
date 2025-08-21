//Falcon-180B DATASET v1.0 Category: Text processing ; Style: calm
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(FILE* file, char* text) {
    char ch;
    int i = 0;
    while((ch = fgetc(file))!= EOF) {
        if(isalpha(ch)) {
            text[i++] = tolower(ch);
        }
    }
    text[i] = '\0';
}

void tokenize(char* text, Word words[]) {
    char* word_start = text;
    int word_count = 0;
    while(*word_start!= '\0') {
        if(isalpha(*word_start)) {
            char* word_end = word_start;
            while(isalnum(*(word_end + 1))) {
                word_end++;
            }
            strncpy(words[word_count].word, word_start, MAX_WORD_LENGTH);
            words[word_count].word[MAX_WORD_LENGTH - 1] = '\0';
            word_start = word_end + 1;
            word_count++;
        } else {
            word_start++;
        }
    }
}

void count_words(Word words[], int num_words) {
    int i;
    for(i = 0; i < num_words; i++) {
        int j;
        for(j = 0; j < i; j++) {
            if(strcmp(words[i].word, words[j].word) == 0) {
                words[i].count = words[j].count + 1;
                break;
            }
        }
        if(j == i) {
            words[i].count = 1;
        }
    }
}

void print_words(Word words[], int num_words) {
    int i;
    for(i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* file;
    char text[100000]; // Assuming file size is less than 100KB
    Word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if(file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, text);
    fclose(file);

    tokenize(text, words);
    count_words(words, num_words);
    print_words(words, num_words);

    return 0;
}