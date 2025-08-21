//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: unmistakable
#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void initialize_word(Word *word) {
    strcpy(word->word, "");
    word->count = 0;
}

bool is_valid_word(char *word) {
    int length = strlen(word);
    if(length < 1 || length > MAX_WORD_LENGTH) {
        return false;
    }
    for(int i = 0; i < length; i++) {
        if(!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

void add_word(Word *word, char *new_word) {
    if(is_valid_word(new_word)) {
        strcpy(word->word, new_word);
        word->count++;
    }
}

void print_word(Word word) {
    printf("%s : %d\n", word.word, word.count);
}

int main() {
    FILE *fp;
    char ch;
    Word word;
    initialize_word(&word);

    fp = fopen("input.txt", "r");
    if(fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while((ch = fgetc(fp))!= EOF) {
        if(isalpha(ch)) {
            char new_word[MAX_WORD_LENGTH];
            int length = 0;
            new_word[length++] = tolower(ch);
            while((ch = fgetc(fp))!= EOF && isalpha(ch)) {
                new_word[length++] = tolower(ch);
            }
            new_word[length] = '\0';
            add_word(&word, new_word);
        }
    }

    fclose(fp);

    printf("Word count:\n");
    print_word(word);

    return 0;
}