//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: artistic
#include <stdio.h>
#include <string.h>

int main() {
    char str[] = "The quick brown fox jumped over the lazy dog.";
    int len = strlen(str);
    printf("Original string: %s\n", str);

    // Reverse the string.
    int i, j;
    for (i = 0, j = len - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
    printf("Reversed string: %s\n", str);

    // Capitalize the first letter of each word.
    for (i = 0; i < len; i++) {
        if (str[i] == ' ' || i == 0) {
            str[i] = toupper(str[i]);
        }
    }
    printf("Capitalized string: %s\n", str);

    // Remove all spaces from the string.
    char newstr[len];
    int k = 0;
    for (i = 0; i < len; i++) {
        if (str[i] != ' ') {
            newstr[k++] = str[i];
        }
    }
    newstr[k] = '\0';
    printf("String without spaces: %s\n", newstr);

    // Find the longest word in the string.
    char longest[len];
    int longestlen = 0;
    for (i = 0; i < len; i++) {
        if (str[i] == ' ' || i == len - 1) {
            if (i - k > longestlen) {
                strncpy(longest, str + k, i - k);
                longestlen = i - k;
            }
            k = i + 1;
        }
    }
    printf("Longest word: %s\n", longest);

    return 0;
}