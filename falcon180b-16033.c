//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000

// Function to reverse a string
void reverse(char* str) {
    int i, j;
    char temp;
    i = 0;
    j = strlen(str)-1;
    while(i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to translate a sentence from English to Alien language
void translate(char* sentence) {
    int i;
    for(i = 0; i < strlen(sentence); i++) {
        if(isalpha(sentence[i])) {
            if(isupper(sentence[i])) {
                sentence[i] = sentence[i] + 32;
            } else {
                sentence[i] = sentence[i] - 32;
            }
        }
    }
    reverse(sentence);
    printf("%s", sentence);
}

// Function to remove leading and trailing spaces from a string
void trim(char* str) {
    int i, j;
    for(i = 0; i < strlen(str); i++) {
        if(!isspace(str[i])) {
            strcpy(str, &str[i]);
            break;
        }
    }
    for(j = strlen(str)-1; j >= 0; j--) {
        if(!isspace(str[j])) {
            str[j+1] = '\0';
            break;
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence to translate to Alien language: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    trim(sentence);
    printf("Alien translation: ");
    translate(sentence);
    return 0;
}