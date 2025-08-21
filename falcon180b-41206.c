//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void reverseString(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove leading and trailing white spaces
    input[strcspn(input, "\n")] = '\0';
    char* str = input + strspn(input, " \t\r\n");

    // Reverse the string
    reverseString(str);

    // Convert to uppercase
    for (int i = 0; str[i]!= '\0'; i++) {
        str[i] = toupper(str[i]);
    }

    // Count the number of vowels
    int vowelCount = 0;
    for (int i = 0; str[i]!= '\0'; i++) {
        if (str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || str[i] == 'O' || str[i] == 'U') {
            vowelCount++;
        }
    }

    // Replace all vowels with '*'
    for (int i = 0; str[i]!= '\0'; i++) {
        if (str[i] == 'A' || str[i] == 'E' || str[i] == 'I' || str[i] == 'O' || str[i] == 'U') {
            str[i] = '*';
        }
    }

    // Print the modified string
    printf("Modified string: %s\n", str);
    printf("Number of vowels: %d\n", vowelCount);

    return 0;
}