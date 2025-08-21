//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: curious
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCES 100
#define MIN_SENTENCE_LENGTH 5

typedef struct{
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
}sentence;

sentence sentences[MAX_SENTENCES];
int num_sentences;

void read_sentences(){
    FILE *fp;
    char ch;
    int i=0;
    fp=fopen("input.txt","r");
    if(fp==NULL){
        printf("Error opening input file\n");
        exit(0);
    }
    while((ch=fgetc(fp))!=EOF){
        if(ch=='.' || ch=='?' || ch=='!'){
            if(i>MIN_SENTENCE_LENGTH){
                sentences[num_sentences].sentence[i]='\0';
                sentences[num_sentences].length=i;
                num_sentences++;
                i=0;
            }
        }
        else if(isalpha(ch)){
            if(i<MAX_SENTENCE_LENGTH-1){
                sentences[num_sentences].sentence[i++]=tolower(ch);
            }
        }
    }
    if(i>MIN_SENTENCE_LENGTH){
        sentences[num_sentences].sentence[i]='\0';
        sentences[num_sentences].length=i;
        num_sentences++;
    }
    fclose(fp);
}

void generate_summary(){
    int i,j,k;
    char summary[MAX_SENTENCE_LENGTH];
    int summary_length=0;
    for(i=0;i<num_sentences;i++){
        for(j=0;j<sentences[i].length;j++){
            summary[summary_length++]=sentences[i].sentence[j];
            if(summary_length>=MAX_SENTENCE_LENGTH-1){
                break;
            }
        }
        summary[summary_length]='\0';
        printf("%s ",summary);
    }
}

int main(){
    read_sentences();
    generate_summary();
    return 0;
}