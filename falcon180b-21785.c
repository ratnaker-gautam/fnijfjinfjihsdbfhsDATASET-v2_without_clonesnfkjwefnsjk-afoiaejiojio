//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct Word{
    char word[MAX_WORD_LENGTH];
    int count;
};

bool compareWords(const void* a, const void* b){
    const struct Word* wordA = (const struct Word*)a;
    const struct Word* wordB = (const struct Word*)b;
    return strcmp(wordA->word, wordB->word) > 0;
}

int main(){
    FILE* file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    int lineCount = 0;
    struct Word words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if(file == NULL){
        printf("Error opening file.\n");
        exit(0);
    }

    while(fgets(line, MAX_WORD_LENGTH, file)!= NULL){
        lineCount++;
        int wordIndex = 0;
        char* token = strtok(line, ",.?!;:");
        while(token!= NULL){
            strcpy(word, token);
            if(wordIndex >= MAX_WORDS){
                printf("Error: Too many unique words.\n");
                exit(0);
            }
            int i;
            for(i = 0; i < strlen(word); i++){
                word[i] = tolower(word[i]);
            }
            struct Word* foundWord = bsearch(word, words, wordCount, sizeof(struct Word), compareWords);
            if(foundWord == NULL){
                strcpy(words[wordCount].word, word);
                words[wordCount].count = 1;
                wordCount++;
            }else{
                foundWord->count++;
            }
            token = strtok(NULL, ",.?!;:");
            wordIndex++;
        }
    }

    printf("Total lines: %d\n", lineCount);
    printf("Total words: %d\n", wordCount);

    qsort(words, wordCount, sizeof(struct Word), compareWords);

    printf("Word\tCount\n");
    for(int i = 0; i < wordCount; i++){
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}