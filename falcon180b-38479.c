//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: brave
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverse_string(char* str) {
    int i = 0, j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void capitalize_string(char* str) {
    int i = 0;

    while (str[i]!= '\0') {
        str[i] = toupper(str[i]);
        i++;
    }
}

void remove_spaces(char* str) {
    int i = 0, j = 0;

    while (str[i]!= '\0') {
        if (!isspace(str[i])) {
            str[j] = str[i];
            j++;
        }
        i++;
    }
    str[j] = '\0';
}

int main() {
    char input_string[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    printf("Original string: %s\n", input_string);
    reverse_string(input_string);
    printf("Reversed string: %s\n", input_string);

    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    printf("Original string: %s\n", input_string);
    capitalize_string(input_string);
    printf("Capitalized string: %s\n", input_string);

    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    printf("Original string: %s\n", input_string);
    remove_spaces(input_string);
    printf("String with spaces removed: %s\n", input_string);

    return 0;
}