//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Define a string
    char str[] = "Hello, world!";

    // Get the length of the string
    int len = strlen(str);

    // Print the string
    printf("The string is: %s\n", str);

    // Reverse the string
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }

    // Print the reversed string
    printf("The reversed string is: %s\n", str);

    // Convert the string to uppercase
    for (int i = 0; i < len; i++) {
        str[i] = toupper(str[i]);
    }

    // Print the uppercase string
    printf("The uppercase string is: %s\n", str);

    // Convert the string to lowercase
    for (int i = 0; i < len; i++) {
        str[i] = tolower(str[i]);
    }

    // Print the lowercase string
    printf("The lowercase string is: %s\n", str);

    // Find the first occurrence of a character in the string
    char ch = 'l';
    int index = strchr(str, ch) - str;

    // Print the index of the first occurrence of the character
    printf("The index of the first occurrence of the character '%c' is: %d\n", ch, index);

    // Find the last occurrence of a character in the string
    index = strrchr(str, ch) - str;

    // Print the index of the last occurrence of the character
    printf("The index of the last occurrence of the character '%c' is: %d\n", ch, index);

    // Find the first occurrence of a substring in the string
    char substring[] = "world";
    index = strstr(str, substring) - str;

    // Print the index of the first occurrence of the substring
    printf("The index of the first occurrence of the substring '%s' is: %d\n", substring, index);

    // Find the last occurrence of a substring in the string
    index = strstr(str + index + 1, substring) - str;

    // Print the index of the last occurrence of the substring
    printf("The index of the last occurrence of the substring '%s' is: %d\n", substring, index);

    // Replace all occurrences of a character in the string with another character
    char old_ch = 'o';
    char new_ch = 'a';
    for (int i = 0; i < len; i++) {
        if (str[i] == old_ch) {
            str[i] = new_ch;
        }
    }

    // Print the string with the replaced character
    printf("The string with the replaced character is: %s\n", str);

    // Remove all occurrences of a character from the string
    for (int i = 0; i < len; i++) {
        if (str[i] == ch) {
            memmove(str + i, str + i + 1, len - i - 1);
            len--;
            i--;
        }
    }

    // Print the string with the removed character
    printf("The string with the removed character is: %s\n", str);

    // Insert a character at a specified index in the string
    index = 5;
    ch = 'X';
    memmove(str + index + 1, str + index, len - index);
    str[index] = ch;
    len++;

    // Print the string with the inserted character
    printf("The string with the inserted character is: %s\n", str);

    // Delete a character at a specified index from the string
    index = 5;
    memmove(str + index, str + index + 1, len - index - 1);
    len--;

    // Print the string with the deleted character
    printf("The string with the deleted character is: %s\n", str);

    return 0;
}