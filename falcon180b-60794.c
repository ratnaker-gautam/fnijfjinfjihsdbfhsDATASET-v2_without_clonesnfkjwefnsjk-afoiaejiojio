//Falcon-180B DATASET v1.0 Category: Database querying ; Style: scientific
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words = 0;

void read_file(FILE* file) {
    char line[MAX_WORD_LENGTH];
    char* word;
    while(fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, " ");
        while(word!= NULL) {
            strcpy(words[num_words], word);
            num_words++;
            word = strtok(NULL, " ");
        }
    }
}

bool search_word(char* word) {
    int i;
    for(i=0; i<num_words; i++) {
        if(strcmp(words[i], word) == 0) {
            return true;
        }
    }
    return false;
}

bool search_phrase(char* phrase) {
    char* word;
    word = strtok(phrase, " ");
    while(word!= NULL) {
        if(!search_word(word)) {
            return false;
        }
        word = strtok(NULL, " ");
    }
    return true;
}

int main() {
    FILE* file;
    file = fopen("example.txt", "r");
    if(file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    read_file(file);
    fclose(file);

    char search[MAX_WORD_LENGTH];
    printf("Enter a word or phrase to search for: ");
    scanf("%s", search);

    if(search_phrase(search)) {
        printf("Found phrase.\n");
    } else if(search_word(search)) {
        printf("Found word.\n");
    } else {
        printf("Not found.\n");
    }

    return 0;
}