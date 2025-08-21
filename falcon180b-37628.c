//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

int word_count = 0;
char words[MAX_WORDS][MAX_WORD_LENGTH];
int frequencies[MAX_WORDS];

int is_word_character(char c) {
    return isalpha(c);
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void add_word(char *word) {
    int i;
    for(i=0;i<word_count;i++) {
        if(strcmp(word, words[i])==0) {
            frequencies[i]++;
            return;
        }
    }
    if(word_count>=MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[word_count], word);
    frequencies[word_count] = 1;
    word_count++;
}

void print_frequency_table() {
    qsort(words, word_count, sizeof(char *), compare_words);
    printf("Word\tFrequency\n");
    for(int i=0;i<word_count;i++) {
        printf("%s\t%d\n", words[i], frequencies[i]);
    }
}

int main() {
    char word[MAX_WORD_LENGTH];
    while(fgets(word, MAX_WORD_LENGTH, stdin)!=NULL) {
        int len = strlen(word);
        if(len>0 && is_word_character(word[0])) {
            word[len-1] = '\0'; // remove newline character
            add_word(word);
        }
    }
    print_frequency_table();
    return 0;
}