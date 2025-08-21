//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: mathematical
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 1000
#define MAX_SENTENCE_LENGTH 1000

typedef struct sentence{
    char words[MAX_SENTENCE_LENGTH];
    int length;
}sentence;

typedef struct paragraph{
    int num_sentences;
    sentence sentences[MAX_SENTENCES];
}paragraph;

void initialize_paragraph(paragraph* p){
    p->num_sentences=0;
}

void add_sentence(paragraph* p, char* sentence){
    int i=0;
    while(i<p->num_sentences && strcmp(p->sentences[i].words,sentence)!=0){
        i++;
    }
    if(i==p->num_sentences){
        strcpy(p->sentences[p->num_sentences].words,sentence);
        p->sentences[p->num_sentences].length=strlen(sentence);
        p->num_sentences++;
    }
}

void print_paragraph(paragraph p){
    int i;
    for(i=0;i<p.num_sentences;i++){
        printf("%s\n",p.sentences[i].words);
    }
}

void summarize_paragraph(paragraph* p, int target_length){
    int i,j;
    for(i=0;i<p->num_sentences;i++){
        if(p->sentences[i].length<=target_length){
            printf("%s ",p->sentences[i].words);
        }
    }
}

int main(){
    paragraph p;
    initialize_paragraph(&p);
    char input[MAX_SENTENCE_LENGTH];
    while(fgets(input,MAX_SENTENCE_LENGTH,stdin)!=NULL){
        add_sentence(&p,input);
    }
    int target_length;
    printf("Enter target length: ");
    scanf("%d",&target_length);
    summarize_paragraph(&p,target_length);
    print_paragraph(p);
    return 0;
}