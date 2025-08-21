//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: expert-level
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

// Custom function to reverse a string
void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; ++i) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Custom function to concatenate two strings
void concatenate_strings(char *dest, const char *src1, const char *src2) {
    int dest_len = strlen(dest);
    int src1_len = strlen(src1);
    int src2_len = strlen(src2);

    strncat(dest, src1, MAX_LENGTH - dest_len);
    strncat(dest, src2, MAX_LENGTH - strlen(dest));
}

int main() {
    char str1[MAX_LENGTH] = "Hello, World!";
    char str2[MAX_LENGTH] = "Goodbye, Cruel World!";
    char str3[MAX_LENGTH];

    printf("Original strings:\n");
    printf("String 1: %s\n", str1);
    printf("String 2: %s\n", str2);

    // Reverse string 1
    reverse_string(str1);
    printf("Reversed string 1: %s\n", str1);

    // Concatenate string 1 and string 2
    concatenate_strings(str3, str1, str2);
    printf("Concatenated strings: %s\n", str3);

    // Compare string 1 and reversed string 1
    if (strcmp(str1, str3) == 0) {
        printf("Strings 1 and concatenated strings are equal.\n");
    } else {
        printf("Strings 1 and concatenated strings are not equal.\n");
    }

    // Search for "World" in string 2
    if (strstr(str2, "World") != NULL) {
        printf("String 2 contains the substring \"World\".\n");
    } else {
        printf("String 2 does not contain the substring \"World\".\n");
    }

    return 0;
}