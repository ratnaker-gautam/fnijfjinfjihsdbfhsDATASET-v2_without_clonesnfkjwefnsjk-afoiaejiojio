//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

//Function to remove punctuations from a string
void removePunctuations(char* str) {
    int i=0,j=0;
    while(str[i]!='\0') {
        if(!isspace(str[i]) &&!ispunct(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

//Function to tokenize a string
void tokenize(char* str, char* tokens[], int size) {
    int i=0,j=0;
    tokens[i] = strtok(str," ");
    while(tokens[i]!=NULL && i<size) {
        i++;
        tokens[i] = strtok(NULL," ");
    }
}

//Function to calculate sentiment score
int calculateSentimentScore(char* str) {
    int positiveWordsCount = 0, negativeWordsCount = 0;
    char* positiveWords[] = {"good","great","awesome","fantastic","amazing"};
    char* negativeWords[] = {"bad","poor","terrible","awful","disappointing"};
    int positiveWordsSize = sizeof(positiveWords)/sizeof(positiveWords[0]);
    int negativeWordsSize = sizeof(negativeWords)/sizeof(negativeWords[0]);
    tokenize(str, positiveWords, positiveWordsSize);
    tokenize(str, negativeWords, negativeWordsSize);
    for(int i=0; i<positiveWordsSize; i++) {
        if(strstr(str, positiveWords[i])!=NULL) {
            positiveWordsCount++;
        }
    }
    for(int i=0; i<negativeWordsSize; i++) {
        if(strstr(str, negativeWords[i])!=NULL) {
            negativeWordsCount++;
        }
    }
    if(positiveWordsCount>negativeWordsCount) {
        return 1; //Positive sentiment
    }
    else if(positiveWordsCount<negativeWordsCount) {
        return -1; //Negative sentiment
    }
    else {
        return 0; //Neutral sentiment
    }
}

int main() {
    char input[1000];
    printf("Enter a sentence: ");
    fgets(input, sizeof(input), stdin);
    removePunctuations(input);
    int sentimentScore = calculateSentimentScore(input);
    if(sentimentScore==1) {
        printf("Positive sentiment\n");
    }
    else if(sentimentScore==-1) {
        printf("Negative sentiment\n");
    }
    else {
        printf("Neutral sentiment\n");
    }
    return 0;
}