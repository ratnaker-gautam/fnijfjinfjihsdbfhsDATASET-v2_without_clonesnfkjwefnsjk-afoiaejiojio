//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024

void generate_random_string(char* str, int len) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    srand(time(NULL));
    for (int i = 0; i < len; i++) {
        str[i] = charset[rand() % strlen(charset)];
    }
    str[len] = '\0';
}

int main() {
    char input_string[MAX_STRING_LENGTH];
    char reversed_string[MAX_STRING_LENGTH];
    char uppercase_string[MAX_STRING_LENGTH];
    char lowercase_string[MAX_STRING_LENGTH];

    printf("Welcome to the String Manipulation Program!\n");
    printf("Please enter a string: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);

    // Remove whitespace from input string
    int len = strlen(input_string);
    int i = 0;
    while (isspace(input_string[i])) {
        i++;
    }
    strcpy(input_string, &input_string[i]);
    len -= i;

    // Reverse the string
    for (int i = 0; i < len / 2; i++) {
        char temp = input_string[i];
        input_string[i] = input_string[len - i - 1];
        input_string[len - i - 1] = temp;
    }

    // Convert to uppercase
    for (int i = 0; i < len; i++) {
        input_string[i] = toupper(input_string[i]);
    }

    // Convert to lowercase
    for (int i = 0; i < len; i++) {
        input_string[i] = tolower(input_string[i]);
    }

    // Print the manipulated string
    printf("\nManipulated string: %s\n", input_string);

    return 0;
}