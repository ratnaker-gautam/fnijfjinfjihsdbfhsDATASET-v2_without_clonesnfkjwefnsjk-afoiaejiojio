//Falcon-180B DATASET v1.0 Category: Text processing ; Style: surrealist
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>
#include<limits.h>

#define MAX_WORDS 5000
#define MAX_WORD_LEN 20
#define MIN_WORD_LEN 3

typedef struct{
    char word[MAX_WORD_LEN];
    int len;
    int freq;
} Word;

Word words[MAX_WORDS];
int num_words=0;

void add_word(char* str){
    int len=strlen(str);
    if(len>=MIN_WORD_LEN && len<=MAX_WORD_LEN){
        for(int i=0;i<num_words;i++){
            if(strcmp(words[i].word,str)==0){
                words[i].freq++;
                return;
            }
        }
        strcpy(words[num_words].word,str);
        words[num_words].len=len;
        words[num_words].freq=1;
        num_words++;
    }
}

void print_words(){
    for(int i=0;i<num_words;i++){
        printf("%s:%d\n",words[i].word,words[i].freq);
    }
}

int main(){
    srand(time(NULL));
    char line[100];
    while(fgets(line,100,stdin)!=NULL){
        char* tok=strtok(line,",.?!;:");
        while(tok!=NULL){
            add_word(tok);
            tok=strtok(NULL,",.?!;:");
        }
    }
    print_words();
    return 0;
}