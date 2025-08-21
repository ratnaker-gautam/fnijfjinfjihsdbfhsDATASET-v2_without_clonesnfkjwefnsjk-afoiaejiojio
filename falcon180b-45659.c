//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: brave
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

// Function to remove punctuation and convert to lowercase
void preprocess(char* string) {
    int i, j;
    char temp[100];
    strcpy(temp, string);
    j = 0;
    for(i=0; string[i]!='\0'; i++) {
        if(!ispunct(string[i])) {
            temp[j++] = tolower(string[i]);
        }
    }
    temp[j] = '\0';
    strcpy(string, temp);
}

// Function to split string into words
void splitWords(char* string, char words[][100]) {
    int i, j;
    char* token;
    j = 0;
    token = strtok(string, " ");
    while(token!=NULL) {
        strcpy(words[j++], token);
        token = strtok(NULL, " ");
    }
}

// Function to calculate sentiment score
int calculateScore(char words[][100], int n) {
    int i, score=0;
    char* posWords[] = {"happy", "joy", "love", "pleasure", "good", "great", "nice", "kind", "sweet", "wonderful"};
    char* negWords[] = {"sad", "angry", "hate", "dislike", "bad", "terrible", "ugly", "rude", "nasty", "awful"};
    for(i=0; i<n; i++) {
        int found=0;
        int k;
        for(k=0; k<10; k++) {
            if(strcmp(words[i], posWords[k])==0) {
                score+=3;
                found=1;
                break;
            }
        }
        if(!found) {
            for(k=0; k<9; k++) {
                if(strcmp(words[i], negWords[k])==0) {
                    score-=3;
                    found=1;
                    break;
                }
            }
        }
    }
    return score;
}

// Function to print sentiment analysis result
void printResult(int score) {
    if(score>0) {
        printf("The text has a positive sentiment.\n");
    }
    else if(score<0) {
        printf("The text has a negative sentiment.\n");
    }
    else {
        printf("The text has a neutral sentiment.\n");
    }
}

int main() {
    char string[1000];
    char words[100][100];
    int n;
    printf("Enter a sentence or paragraph: ");
    fgets(string, 1000, stdin);
    preprocess(string);
    splitWords(string, words);
    n = sizeof(words)/sizeof(words[0]);
    int score = calculateScore(words, n);
    printResult(score);
    return 0;
}