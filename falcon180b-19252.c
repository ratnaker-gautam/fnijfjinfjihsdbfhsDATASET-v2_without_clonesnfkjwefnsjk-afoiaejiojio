//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORD_LEN 20
#define MAX_SENTENCE_LEN 100

int is_valid_word(char *word) {
    int len = strlen(word);
    if(len <= 0 || len > MAX_WORD_LEN) {
        return 0;
    }
    for(int i=0; i<len; i++) {
        if(!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

int count_words(char *sentence) {
    char *word = strtok(sentence, " ");
    int count = 0;
    while(word!= NULL) {
        if(is_valid_word(word)) {
            count++;
        }
        word = strtok(NULL, " ");
    }
    return count;
}

int count_sentences(char *paragraph) {
    char *sentence = strtok(paragraph, ".");
    int count = 0;
    while(sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".");
    }
    return count;
}

int main() {
    char paragraph[MAX_SENTENCE_LEN];
    printf("Enter a paragraph: ");
    fgets(paragraph, MAX_SENTENCE_LEN, stdin);

    int num_words = count_words(paragraph);
    int num_sentences = count_sentences(paragraph);

    printf("Number of words: %d\n", num_words);
    printf("Number of sentences: %d\n", num_sentences);

    return 0;
}