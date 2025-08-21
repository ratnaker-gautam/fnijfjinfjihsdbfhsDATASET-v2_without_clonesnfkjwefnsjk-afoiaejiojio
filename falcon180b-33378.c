//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 1000

void reverse_string(char* str) {
    int length = strlen(str);
    char reversed[MAX_STRING_LENGTH];
    int j = length - 1;
    for (int i = 0; i < length; i++) {
        reversed[i] = str[j];
        j--;
    }
    strcpy(str, reversed);
}

void capitalize_string(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

void count_vowels(char* str) {
    int count = 0;
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        if (isalpha(str[i])) {
            if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
                count++;
            }
        }
    }
    printf("The number of vowels in the string is: %d\n", count);
}

int main() {
    char input_string[MAX_STRING_LENGTH];
    printf("Enter a string: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);
    printf("The original string is: %s\n", input_string);
    reverse_string(input_string);
    printf("The reversed string is: %s\n", input_string);
    capitalize_string(input_string);
    printf("The capitalized string is: %s\n", input_string);
    count_vowels(input_string);
    return 0;
}