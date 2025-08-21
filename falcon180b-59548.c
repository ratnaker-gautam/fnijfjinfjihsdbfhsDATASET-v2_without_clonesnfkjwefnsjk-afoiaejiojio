//Falcon-180B DATASET v1.0 Category: Text processing ; Style: irregular
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_STR_LEN 1000

typedef struct {
    char *str;
    int len;
} string_t;

int is_palindrome(char *str) {
    int i, j;
    for(i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if(tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }
    return 1;
}

void reverse_string(char *str) {
    int i, j;
    char temp;
    for(i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char input[MAX_STR_LEN];
    string_t longest_palindrome = {"", 0};
    printf("Enter a string: ");
    fgets(input, MAX_STR_LEN, stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character
    
    int i, j;
    for(i = 0; i < strlen(input); i++) {
        for(j = i + 1; j <= strlen(input); j++) {
            string_t substring = {&input[i], j - i};
            if(is_palindrome(&substring.str[0]) && substring.len > longest_palindrome.len) {
                longest_palindrome.str = substring.str;
                longest_palindrome.len = substring.len;
            }
        }
    }
    
    printf("Longest palindrome substring: %s\n", longest_palindrome.str);
    return 0;
}