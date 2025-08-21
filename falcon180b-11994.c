//Falcon-180B DATASET v1.0 Category: Data mining ; Style: excited
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct{
    char word[MAX_WORD_LENGTH];
    int count;
}WordFrequency;

void readTextFile(FILE* fp, char* text){
    int ch;
    while((ch=fgetc(fp))!=EOF){
        text[strlen(text)]=ch;
    }
    text[strlen(text)]='\0';
}

void tokenize(char* text, WordFrequency* wf){
    char* token=strtok(text, ",.?!;:");
    while(token!=NULL){
        int i;
        for(i=0;i<strlen(token);i++){
            if(!isalpha(token[i])){
                token[i]='\0';
                break;
            }
        }
        strcpy(wf->word, token);
        wf->count++;
        wf++;
        token=strtok(NULL, ",.?!;:");
    }
}

void sortWords(WordFrequency* wf, int n){
    int i,j;
    WordFrequency temp;
    for(i=0;i<n-1;i++){
        for(j=i+1;j<n;j++){
            if(wf[i].count<wf[j].count){
                temp=wf[i];
                wf[i]=wf[j];
                wf[j]=temp;
            }
        }
    }
}

void printWords(WordFrequency* wf, int n){
    int i;
    for(i=0;i<n;i++){
        printf("%s: %d\n", wf[i].word, wf[i].count);
    }
}

int main(){
    FILE* fp;
    char text[1000000];
    WordFrequency wf[MAX_WORDS];
    int n=0;

    fp=fopen("input.txt", "r");
    if(fp==NULL){
        printf("Error opening file\n");
        exit(1);
    }

    readTextFile(fp, text);
    fclose(fp);

    tokenize(text, wf);
    sortWords(wf, n);
    printWords(wf, n);

    return 0;
}