//Falcon2-11B DATASET v1.0 Category: String manipulation ; Style: introspective
#include <stdio.h>
#include <string.h>

int main() {
    char str[] = "Hello, World!";
    printf("Original string: %s\n", str);

    // Find the length of the string
    int length = strlen(str);
    printf("Length of the string: %d\n", length);

    // Reverse the string
    char reverse_str[length + 1];
    for (int i = 0; i < length; i++) {
        reverse_str[i] = str[length - i - 1];
    }
    reverse_str[length] = '\0';
    printf("Reversed string: %s\n", reverse_str);

    // Count the number of vowels in the string
    int vowel_count = 0;
    for (int i = 0; i < length; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            vowel_count++;
        }
    }
    printf("Number of vowels: %d\n", vowel_count);

    // Replace the vowels with asterisks
    for (int i = 0; i < length; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            str[i] = '*';
        }
    }
    printf("Modified string: %s\n", str);

    // Convert the string to uppercase
    for (int i = 0; i < length; i++) {
        str[i] = toupper(str[i]);
    }
    printf("String in uppercase: %s\n", str);

    // Convert the string to lowercase
    for (int i = 0; i < length; i++) {
        str[i] = tolower(str[i]);
    }
    printf("String in lowercase: %s\n", str);

    return 0;
}