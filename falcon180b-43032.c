//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Claude Shannon
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include<stdbool.h>
#include<math.h>
#define TRUE 1
#define FALSE 0
#define SIZE 100

typedef struct{
    char word[10];
    int count;
}WordFrequency;

int main(){
    FILE *inputFile;
    char ch;
    int i = 0;
    char sentence[100];
    inputFile = fopen("input.txt","r");
    if(inputFile == NULL){
        printf("Error opening file");
        exit(0);
    }
    WordFrequency words[SIZE];
    for(i=0;i<SIZE;i++){
        strcpy(words[i].word,"");
        words[i].count = 0;
    }
    while((ch = fgetc(inputFile))!= EOF){
        if(isalpha(ch)){
            strcat(sentence,&ch);
        }
        else if(isspace(ch)){
            int j;
            for(j=0;j<i;j++){
                if(strcmp(sentence,words[j].word) == 0){
                    words[j].count++;
                }
                else{
                    strcpy(words[i].word,sentence);
                    words[i].count = 1;
                    i++;
                }
            }
            memset(sentence,0,sizeof(sentence));
        }
    }
    fclose(inputFile);
    printf("Enter the word to search: ");
    scanf("%s",sentence);
    int index = -1;
    for(i=0;i<i;i++){
        if(strcmp(sentence,words[i].word) == 0){
            index = i;
            break;
        }
    }
    if(index == -1){
        printf("Word not found");
    }
    else{
        printf("Frequency of %s is %d",words[index].word,words[index].count);
    }
    return 0;
}