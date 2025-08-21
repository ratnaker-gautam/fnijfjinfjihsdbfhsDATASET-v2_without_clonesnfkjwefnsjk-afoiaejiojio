//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverse(char* str, int start, int end) {
    char temp;
    while (start < end) {
        temp = *(str+start);
        *(str+start) = *(str+end);
        *(str+end) = temp;
        start++;
        end--;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* str, int start, int end) {
    while (start < end) {
        if (*(str+start)!= *(str+end)) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

// Function to translate a string into Cat Language
void catify(char* str, int start, int end) {
    if (end - start <= 1) {
        return;
    }
    if (isPalindrome(str, start, end)) {
        *(str+end) = '\0';
        reverse(str, start, end-1);
        strcat(str, " ");
        strcat(str, "meow");
    }
    else {
        reverse(str, start, end);
        strcat(str, " ");
        strcat(str, "meow");
        reverse(str, start, end);
    }
}

// Function to recursively call catify on each word in a sentence
void catifySentence(char* sentence) {
    int i = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        catify(word, 0, strlen(word)-1);
        i++;
        word = strtok(NULL, " ");
    }
}

int main() {
    char sentence[1000];
    printf("Enter a sentence: ");
    fgets(sentence, 1000, stdin);
    catifySentence(sentence);
    printf("%s", sentence);
    return 0;
}