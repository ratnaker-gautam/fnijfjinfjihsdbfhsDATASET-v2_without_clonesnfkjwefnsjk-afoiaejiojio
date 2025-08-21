//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1000 // Maximum length of strings

int main() {
    char str1[MAX_STR_LEN], str2[MAX_STR_LEN];
    int len1, len2;

    // Read two strings from user
    printf("Enter first string: ");
    scanf("%s", str1);
    printf("Enter second string: ");
    scanf("%s", str2);

    // Calculate length of both strings
    len1 = strlen(str1);
    len2 = strlen(str2);

    // Concatenate strings
    char* concat = malloc((len1 + len2) * sizeof(char));
    strcat(concat, str1);
    strcat(concat, str2);

    // Reverse concatenated string
    char* reverse = malloc((len1 + len2) * sizeof(char));
    strcpy(reverse, concat);
    reverse_string(reverse);

    // Output results
    printf("Concatenated string: %s\n", concat);
    printf("Reversed string: %s\n", reverse);

    return 0;
}

// Function to reverse a string
void reverse_string(char* str) {
    int len = strlen(str);
    char* start = str;
    char* end = str + len - 1;

    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}