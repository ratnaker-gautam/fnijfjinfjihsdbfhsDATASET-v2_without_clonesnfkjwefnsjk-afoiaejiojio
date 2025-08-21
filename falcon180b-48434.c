//Falcon-180B DATASET v1.0 Category: Educational ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LEN 1000
#define MAX_WORDS 100

typedef struct {
    char word[MAX_LEN];
    int count;
} WordCount;

int compare(const void* a, const void* b) {
    WordCount* wc1 = (WordCount*)a;
    WordCount* wc2 = (WordCount*)b;
    
    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

void read_file(FILE* fp, char* text) {
    char ch;
    int i = 0;
    
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            text[i++] = tolower(ch);
        } else if (isspace(ch)) {
            text[i] = '\0';
            i = 0;
        }
    }
    
    text[i] = '\0';
}

void count_words(char* text, WordCount* word_counts, int num_words) {
    char* token;
    int i = 0;
    
    token = strtok(text, ",.?!;:");
    
    while (token!= NULL && i < num_words) {
        if (strlen(token) > 0) {
            strcpy(word_counts[i].word, token);
            word_counts[i].count++;
            i++;
        }
        
        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount* word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare);
    
    for (int i = 0; i < num_words; i++) {
        printf("%-20s %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE* fp;
    char text[MAX_LEN];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    
    fp = fopen("input.txt", "r");
    
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    
    read_file(fp, text);
    count_words(text, word_counts, MAX_WORDS);
    print_word_counts(word_counts, num_words);
    
    fclose(fp);
    
    return 0;
}