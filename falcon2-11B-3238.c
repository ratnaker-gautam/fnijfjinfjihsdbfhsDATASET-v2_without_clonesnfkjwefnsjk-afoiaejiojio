//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int is_vowel(char c) {
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

int main() {
    char word[MAX_LENGTH];
    int i, j, n, flag;
    int lower = 0;
    int upper = 0;
    int digit = 0;
    int special = 0;

    printf("Enter a word: ");
    fgets(word, MAX_LENGTH, stdin);
    n = strlen(word);
    word[n] = '\0';

    for (i = 0; i < n; i++) {
        if (isalpha(word[i])) {
            if (isupper(word[i])) {
                upper++;
            } else {
                lower++;
            }
        } else if (isdigit(word[i])) {
            digit++;
        } else {
            special++;
        }
    }

    if (upper > 0 || lower > 0 || digit > 0 || special > 0) {
        flag = 1;
    } else {
        flag = 0;
    }

    if (flag == 0) {
        printf("The word is not a palindrome.\n");
    } else {
        printf("The word is a palindrome.\n");
    }

    return 0;
}