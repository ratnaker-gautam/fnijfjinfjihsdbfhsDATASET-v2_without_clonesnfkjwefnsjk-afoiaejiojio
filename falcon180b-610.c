//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 100

// Function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    char* token = strtok(str, " ");
    while(token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to extract words from a string
char* extractWords(char* str) {
    char* words[MAX_WORD_COUNT];
    int count = 0;
    char* token = strtok(str, " ");
    while(token!= NULL && count < MAX_WORD_COUNT) {
        strcpy(words[count], token);
        count++;
        token = strtok(NULL, " ");
    }
    return words;
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int length = strlen(str);
    for(int i = 0; i < length/2; i++) {
        if(tolower(str[i])!= tolower(str[length-i-1])) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a string contains only letters and spaces
int isValidString(char* str) {
    int length = strlen(str);
    for(int i = 0; i < length; i++) {
        if(!isalpha(str[i]) &&!isspace(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to recursively generate all possible substrings of a string
void generateSubstrings(char* str, int start, int end, int depth) {
    if(depth == MAX_LENGTH) {
        if(isValidString(str) && countWords(str) >= 2) {
            if(isPalindrome(str)) {
                printf("%s\n", str);
            }
        }
        return;
    }
    for(int i = start; i <= end; i++) {
        str[i] = '\0';
        generateSubstrings(str, i+1, end, depth+1);
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    generateSubstrings(input, 0, strlen(input)-1, 0);
    return 0;
}