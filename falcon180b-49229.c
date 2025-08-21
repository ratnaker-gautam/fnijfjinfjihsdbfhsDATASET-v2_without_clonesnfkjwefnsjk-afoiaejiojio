//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>

#define MAX_SIZE 1000000
#define ALPHABET_SIZE 26

//Function to remove all non-alphabetic characters from a string
void removeNonAlphabetic(char* str) {
    int i = 0, j = 0;
    while(str[i]) {
        if(isalpha(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

//Function to count the frequency of each word in the given string
void countFrequency(char* str) {
    int i, j, k;
    char word[100];
    for(i=0; str[i]; i++) {
        if(isalpha(str[i])) {
            j = 0;
            while(isalpha(str[i])) {
                word[j++] = tolower(str[i]);
                i++;
            }
            word[j] = '\0';
            for(k=0; k<ALPHABET_SIZE; k++) {
                if(word[0] == (char)('a'+k)) {
                    printf("%c : %d\n", (char)('a'+k), 1);
                    break;
                }
            }
        }
    }
}

int main() {
    FILE* fp;
    char ch;
    char str[MAX_SIZE];
    int i = 0;

    //Opening the file in read mode
    fp = fopen("input.txt", "r");
    if(fp == NULL) {
        printf("Error in opening the file\n");
        exit(1);
    }

    //Reading the file character by character and storing it in the string
    while((ch = fgetc(fp))!= EOF) {
        str[i++] = ch;
    }
    fclose(fp);

    //Removing all non-alphabetic characters from the string
    removeNonAlphabetic(str);

    //Counting the frequency of each word in the string
    countFrequency(str);

    return 0;
}