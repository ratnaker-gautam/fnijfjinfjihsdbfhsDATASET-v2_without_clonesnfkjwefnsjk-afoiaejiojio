//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: rigorous
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>

#define MAX_WORDS 10000
#define MIN_WORD_LEN 3

struct word_count{
    char word[50];
    int count;
};

struct word_count words[MAX_WORDS];
int num_words = 0;

void read_words(char *filename){
    FILE *fp;
    char line[1000];
    char *token;
    int len;
    fp = fopen(filename, "r");
    if(fp == NULL){
        printf("Error: Unable to open file %s\n", filename);
        exit(1);
    }
    while(fgets(line, sizeof(line), fp)!= NULL){
        token = strtok(line, ",.?!;:-_\"'");
        while(token!= NULL){
            len = strlen(token);
            if(len >= MIN_WORD_LEN){
                int i;
                for(i = 0; i < num_words; i++){
                    if(strcmp(words[i].word, token) == 0){
                        words[i].count++;
                        break;
                    }
                }
                if(i == num_words){
                    strcpy(words[num_words].word, token);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, ",.?!;:-_\"'");
        }
    }
    fclose(fp);
}

void print_results(){
    int i;
    for(i = 0; i < num_words; i++){
        printf("%s : %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]){
    if(argc!= 2){
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    read_words(argv[1]);
    print_results();
    return 0;
}