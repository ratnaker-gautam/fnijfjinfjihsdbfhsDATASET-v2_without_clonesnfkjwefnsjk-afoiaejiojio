//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: relaxed
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_SIZE 100

//Structure to store each word along with its frequency
typedef struct WordFreq{
    char word[MAX_WORD_SIZE];
    int freq;
}WordFreq;

//Function to compare two WordFreq structures based on frequency
int compare(const void *a, const void *b){
    WordFreq *word1 = (WordFreq*)a;
    WordFreq *word2 = (WordFreq*)b;
    
    if(word1->freq > word2->freq)
        return -1;
    else if(word1->freq < word2->freq)
        return 1;
    else
        return 0;
}

//Function to read the log file and store words in an array
void readLogFile(FILE *fp, char log[MAX_LOG_SIZE], WordFreq words[MAX_WORD_SIZE]){
    char ch;
    int i = 0;
    while((ch = fgetc(fp))!= EOF){
        //Remove all special characters and convert to lowercase
        if(isalpha(ch)){
            log[i] = tolower(ch);
            i++;
        }
    }
    log[i] = '\0';
    
    //Tokenize the log string into words
    char *token = strtok(log, " ");
    while(token!= NULL){
        strcpy(words[i].word, token);
        words[i].freq = 1;
        i++;
        token = strtok(NULL, " ");
    }
}

//Function to print the word frequency in descending order
void printFreq(WordFreq words[MAX_WORD_SIZE], int n){
    qsort(words, n, sizeof(WordFreq), compare);
    for(int i=0; i<n; i++){
        printf("%s: %d\n", words[i].word, words[i].freq);
    }
}

int main(){
    FILE *fp;
    char log[MAX_LOG_SIZE];
    WordFreq words[MAX_WORD_SIZE];
    
    //Open the log file
    fp = fopen("logfile.txt", "r");
    if(fp == NULL){
        printf("Error opening log file.\n");
        exit(1);
    }
    
    //Read the log file and store words in an array
    readLogFile(fp, log, words);
    
    //Print the word frequency in descending order
    printf("Word frequency:\n");
    printFreq(words, MAX_WORD_SIZE);
    
    fclose(fp);
    return 0;
}