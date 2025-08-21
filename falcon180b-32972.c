//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

void reverse_string(char *str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void capitalize_string(char *str) {
    int i;
    for (i = 0; str[i]!= '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

void remove_whitespace(char *str) {
    int i, j;
    for (i = j = 0; str[i]!= '\0'; i++) {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

void count_chars(char *str) {
    int i, count = 0;
    for (i = 0; str[i]!= '\0'; i++) {
        count++;
    }
    printf("The length of the string is %d\n", count);
}

void count_words(char *str) {
    int i, count = 0, in_word = 0;
    for (i = 0; str[i]!= '\0'; i++) {
        if (isspace(str[i])) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
    }
    printf("The number of words in the string is %d\n", count);
}

int main() {
    char str[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);
    printf("Original string: %s\n", str);
    reverse_string(str);
    printf("Reversed string: %s\n", str);
    capitalize_string(str);
    printf("Capitalized string: %s\n", str);
    remove_whitespace(str);
    printf("String with whitespace removed: %s\n", str);
    count_chars(str);
    count_words(str);
    return 0;
}