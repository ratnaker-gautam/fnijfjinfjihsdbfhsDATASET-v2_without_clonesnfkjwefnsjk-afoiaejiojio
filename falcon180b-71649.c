//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: romantic
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<ctype.h>
#include<string.h>
#include<math.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct{
    char word[MAX_WORD_LENGTH];
    int length;
    int position;
}Word;

typedef struct{
    Word words[MAX_WORDS];
    int numWords;
    int maxWordLength;
}Ebook;

Ebook createEbook(){
    Ebook ebook = {0};
    ebook.numWords = 0;
    ebook.maxWordLength = 0;
    return ebook;
}

void readEbook(FILE* file, Ebook* ebook){
    char line[10000];
    while(fgets(line, 10000, file)!= NULL){
        int i, j;
        for(i = 0; i < strlen(line); i++){
            if(isalpha(line[i])){
                if(ebook->numWords == MAX_WORDS){
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                Word word = {0};
                for(j = i; j < strlen(line); j++){
                    if(isalpha(line[j])){
                        strncat(word.word, &line[j], 1);
                    }else{
                        break;
                    }
                }
                word.length = strlen(word.word);
                if(word.length > ebook->maxWordLength){
                    ebook->maxWordLength = word.length;
                }
                ebook->words[ebook->numWords] = word;
                ebook->numWords++;
            }
        }
    }
    ebook->maxWordLength += 2;
    ebook->words[ebook->numWords] = (Word){0};
    ebook->words[ebook->numWords].length = ebook->maxWordLength;
    ebook->numWords++;
}

void displayEbook(Ebook ebook){
    int i;
    for(i = 0; i < ebook.numWords; i++){
        printf("%s ", ebook.words[i].word);
    }
    printf("\n");
}

int main(){
    FILE* file;
    Ebook ebook;
    file = fopen("ebook.txt", "r");
    if(file == NULL){
        printf("Error: File not found.\n");
        exit(1);
    }
    readEbook(file, &ebook);
    fclose(file);
    displayEbook(ebook);
    return 0;
}