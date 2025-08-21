//Code Llama-13B DATASET v1.0 Category: String manipulation ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 100

int main() {
    char str[MAX_LEN];
    int len;

    printf("Enter a string: ");
    fgets(str, MAX_LEN, stdin);

    len = strlen(str);

    // Remove whitespace characters at the end of the string
    while (len > 0 && str[len - 1] == ' ') {
        str[len - 1] = '\0';
        len--;
    }

    // Remove whitespace characters at the beginning of the string
    while (len > 0 && str[0] == ' ') {
        for (int i = 0; i < len - 1; i++) {
            str[i] = str[i + 1];
        }
        len--;
    }

    // Remove duplicate characters
    for (int i = 0; i < len - 1; i++) {
        if (str[i] == str[i + 1]) {
            for (int j = i + 1; j < len - 1; j++) {
                str[j] = str[j + 1];
            }
            len--;
        }
    }

    // Remove vowels
    for (int i = 0; i < len - 1; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            for (int j = i; j < len - 1; j++) {
                str[j] = str[j + 1];
            }
            len--;
        }
    }

    printf("Modified string: %s\n", str);

    return 0;
}