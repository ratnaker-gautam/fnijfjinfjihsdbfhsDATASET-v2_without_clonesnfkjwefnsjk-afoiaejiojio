//Falcon-180B DATASET v1.0 Category: Text processing ; Style: detailed
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_SIZE 1000

typedef struct{
    char *word;
    int frequency;
}WordFrequency;

void initialize(WordFrequency *wordFrequency, int size){
    int i;
    for(i=0;i<size;i++){
        wordFrequency[i].word = (char*)malloc(MAX_SIZE*sizeof(char));
        wordFrequency[i].frequency = 0;
    }
}

void addWord(WordFrequency *wordFrequency, int size, char *word){
    int i;
    for(i=0;i<size;i++){
        if(strcmp(wordFrequency[i].word,word) == 0){
            wordFrequency[i].frequency++;
            return;
        }
    }
    wordFrequency[size].word = strdup(word);
    wordFrequency[size].frequency = 1;
    size++;
}

void printWords(WordFrequency *wordFrequency, int size){
    int i;
    for(i=0;i<size;i++){
        printf("%s : %d\n",wordFrequency[i].word,wordFrequency[i].frequency);
    }
}

int main(){
    FILE *file;
    char ch;
    char word[MAX_SIZE];
    int size = 0;
    WordFrequency wordFrequency[MAX_SIZE];

    initialize(wordFrequency,MAX_SIZE);

    file = fopen("input.txt","r");

    if(file == NULL){
        printf("Error opening file\n");
        return 0;
    }

    while((ch = fgetc(file))!= EOF){
        if(isalpha(ch)){
            word[0] = ch;
            int j = 1;
            while((ch = fgetc(file))!= EOF && isalnum(ch)){
                word[j] = ch;
                j++;
            }
            word[j] = '\0';
            addWord(wordFrequency,size,word);
        }
    }

    fclose(file);

    printWords(wordFrequency,size);

    return 0;
}