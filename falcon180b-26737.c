//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surrealist
#include<stdio.h>
#include<ctype.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<time.h>
#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20
typedef struct word_count{
    char word[MAX_WORD_LENGTH];
    int count;
}word_count;

word_count words[MAX_WORDS];
int num_words=0;

void add_word(char* word){
    if(num_words>=MAX_WORDS){
        printf("Too many words!\n");
        return;
    }
    int len=strlen(word);
    if(len>MAX_WORD_LENGTH){
        printf("Word is too long!\n");
        return;
    }
    strcpy(words[num_words].word,word);
    words[num_words].count=1;
    num_words++;
}

void print_word_counts(){
    printf("Word\tCount\n");
    for(int i=0;i<num_words;i++){
        printf("%s\t%d\n",words[i].word,words[i].count);
    }
}

int compare(const void* a,const void* b){
    word_count* w1=(word_count*)a;
    word_count* w2=(word_count*)b;
    return strcmp(w1->word,w2->word);
}

void sort_words(){
    qsort(words,num_words,sizeof(word_count),compare);
}

int main(){
    srand(time(0));
    char line[100];
    while(fgets(line,sizeof(line),stdin)){
        char* word=strtok(line," \n\t.,!?;:\"'");
        while(word){
            add_word(word);
            word=strtok(0," \n\t.,!?;:\"'");
        }
    }
    sort_words();
    print_word_counts();
    return 0;
}