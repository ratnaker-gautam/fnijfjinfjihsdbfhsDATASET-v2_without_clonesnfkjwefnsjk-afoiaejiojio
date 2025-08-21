//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: artistic
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word{
    char word[MAX_WORD_LEN];
    int count;
};

int main(){
    FILE* fp;
    char line[100];
    char* token;
    struct word words[MAX_WORDS];
    int num_words=0;
    int i;
    fp=fopen("input.txt","r");
    if(fp==NULL){
        printf("Cannot open input file\n");
        exit(1);
    }
    while(fgets(line,100,fp)!=NULL){
        token=strtok(line,",.?!\n");
        while(token!=NULL){
            for(i=0;i<num_words;i++){
                if(strcmp(token,words[i].word)==0){
                    words[i].count++;
                    break;
                }
            }
            if(i==num_words){
                strcpy(words[num_words].word,token);
                words[num_words].count=1;
                num_words++;
                if(num_words==MAX_WORDS){
                    printf("Maximum number of words reached\n");
                    exit(1);
                }
            }
            token=strtok(NULL,",.?!\n");
        }
    }
    fclose(fp);
    printf("Enter the word to translate: ");
    scanf("%s",line);
    for(i=0;i<num_words;i++){
        if(strcmp(line,words[i].word)==0){
            printf("%s -> %s\n",line,words[i].word);
            break;
        }
    }
    if(i==num_words){
        printf("%s not found\n",line);
    }
    return 0;
}