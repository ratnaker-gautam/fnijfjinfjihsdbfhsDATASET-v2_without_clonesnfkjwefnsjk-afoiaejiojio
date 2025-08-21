//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Declare a string and initialize it with a value
    char str[] = "Hello, world!";

    // Print the original string
    printf("Original string: %s\n", str);

    // Use the strlen() function to get the length of the string
    int len = strlen(str);

    // Iterate over the string and print each character
    printf("Characters in the string: ");
    for (int i = 0; i < len; i++) {
        printf("%c ", str[i]);
    }

    // Use the strcpy() function to copy the string to another variable
    char str2[20];
    strcpy(str2, str);

    // Print the copied string
    printf("\nCopied string: %s\n", str2);

    // Use the strcat() function to concatenate two strings
    strcat(str, "!");

    // Print the concatenated string
    printf("Concatenated string: %s\n", str);

    // Use the strcmp() function to compare two strings
    int result = strcmp(str, str2);

    // Print the result of the comparison
    if (result == 0) {
        printf("The strings are equal.\n");
    } else {
        printf("The strings are different.\n");
    }

    // Use the toupper() function to convert a string to uppercase
    char str3[20];
    strcpy(str3, str);

    for (int i = 0; i < len; i++) {
        str3[i] = toupper(str3[i]);
    }

    // Print the uppercase string
    printf("Uppercase string: %s\n", str3);

    // Use the tolower() function to convert a string to lowercase
    for (int i = 0; i < len; i++) {
        str3[i] = tolower(str3[i]);
    }

    // Print the lowercase string
    printf("Lowercase string: %s\n", str3);

    // Use the strstr() function to find a substring within a string
    char *ptr = strstr(str, "world");

    // Print the substring if it was found
    if (ptr != NULL) {
        printf("Substring found: %s\n", ptr);
    } else {
        printf("Substring not found.\n");
    }

    // Use the strtok() function to tokenize a string
    char *token;
    char *delimiters = " ,";

    // Tokenize the string
    token = strtok(str, delimiters);
    while (token != NULL) {
        printf("Token: %s\n", token);
        token = strtok(NULL, delimiters);
    }

    return 0;
}