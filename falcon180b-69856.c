//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

#define MAX_WORD_SIZE 100
#define MAX_SENTENCE_SIZE 500

typedef struct{
    char word[MAX_WORD_SIZE];
    int count;
}WordCount;

typedef struct{
    char sentence[MAX_SENTENCE_SIZE];
    int length;
    WordCount words[MAX_WORD_SIZE];
}Sentence;

void init_word_count(WordCount* word_count){
    memset(word_count, 0, sizeof(WordCount));
}

void add_word(Sentence* sentence, char* word){
    int word_length = strlen(word);
    if(word_length > MAX_WORD_SIZE){
        printf("Error: Word is too long\n");
        return;
    }
    for(int i=0; i<sentence->length; i++){
        if(strcmp(sentence->words[i].word, word) == 0){
            sentence->words[i].count++;
            return;
        }
    }
    strcpy(sentence->words[sentence->length].word, word);
    sentence->words[sentence->length].count = 1;
    sentence->length++;
}

void print_word_count(WordCount* word_count){
    if(word_count->count == 0){
        printf("No occurrences of word found\n");
        return;
    }
    printf("Word: %s\n", word_count->word);
    printf("Occurrences: %d\n", word_count->count);
}

void print_sentence_count(Sentence* sentence){
    printf("Sentence:\n%s\n", sentence->sentence);
    for(int i=0; i<sentence->length; i++){
        print_word_count(&sentence->words[i]);
    }
}

int main(){
    char sentence[MAX_SENTENCE_SIZE];
    printf("Enter a sentence:\n");
    fgets(sentence, MAX_SENTENCE_SIZE, stdin);
    Sentence parsed_sentence;
    parsed_sentence.length = 0;
    char word[MAX_WORD_SIZE];
    char* token = strtok(sentence, ",.?!;:");
    while(token!= NULL){
        strcpy(word, token);
        add_word(&parsed_sentence, word);
        token = strtok(NULL, ",.?!;:");
    }
    print_sentence_count(&parsed_sentence);
    return 0;
}