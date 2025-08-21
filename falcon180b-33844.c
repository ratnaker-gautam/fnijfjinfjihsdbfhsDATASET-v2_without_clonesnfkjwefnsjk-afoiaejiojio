//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: secure
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int length;
} Word;

void generateRandomWords(Word words[]) {
    char vowels[] = "aeiouAEIOU";
    char consonants[] = "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";
    int i;
    for(i=0;i<MAX_WORDS;i++) {
        int wordLength = rand()%6+4;
        words[i].length = wordLength;
        strcpy(words[i].word,"");
        int j;
        for(j=0;j<wordLength;j++) {
            int choice = rand()%2;
            if(choice==0) {
                words[i].word[j] = vowels[rand()%5];
            } else {
                words[i].word[j] = consonants[rand()%26];
            }
        }
        words[i].word[wordLength] = '\0';
    }
}

int main() {
    Word words[MAX_WORDS];
    generateRandomWords(words);
    int score=0;
    int wrong=0;
    int i;
    for(i=0;i<MAX_WORDS;i++) {
        printf("Word %d: %s\n",i+1,words[i].word);
        char input[MAX_WORD_LENGTH+1];
        fgets(input,MAX_WORD_LENGTH+1,stdin);
        input[strcspn(input,"\n")] = '\0';
        if(strcmp(input,words[i].word)==0) {
            score++;
        } else {
            wrong++;
        }
    }
    printf("Your final score is %d out of %d words.\n",score,MAX_WORDS);
    printf("You got %d words wrong.\n",wrong);
    return 0;
}