//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: creative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverse_string(char* str) {
    int len = strlen(str);
    int i = 0;
    int j = len - 1;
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
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

void remove_spaces(char* str) {
    int len = strlen(str);
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

void replace_char(char* str, char from, char to) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] == from) {
            str[i] = to;
        }
    }
}

int main() {
    char input_str[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input_str, MAX_LENGTH, stdin);
    input_str[strcspn(input_str, "\n")] = '\0'; // remove newline character
    printf("Original string: %s\n", input_str);

    reverse_string(input_str);
    printf("Reversed string: %s\n", input_str);

    capitalize_string(input_str);
    printf("Capitalized string: %s\n", input_str);

    remove_spaces(input_str);
    printf("String without spaces: %s\n", input_str);

    char from = 'a';
    char to = 'b';
    replace_char(input_str, from, to);
    printf("String with '%c' replaced with '%c': %s\n", from, to, input_str);

    return 0;
}