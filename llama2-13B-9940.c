//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_STR_LEN 1024

void string_reverse(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void string_shuffle(char *str) {
    int i, j, k;
    char temp;

    for (i = 0, j = 0; i < strlen(str); i++) {
        temp = str[i];
        j = (int)(rand() % (i + 1));
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char str[] = "Hello, world!";
    char *p;

    printf("Original string: %s\n", str);

    // Reverse the string
    string_reverse(str);
    printf("Reversed string: %s\n", str);

    // Shuffle the string
    string_shuffle(str);
    printf("Shuffled string: %s\n", str);

    // Check if the string is still valid
    p = str;
    for (int i = 0; i < strlen(str); i++) {
        if (*p == '\0') {
            break;
        }
        p++;
    }
    if (p == str) {
        printf("String is still valid\n");
    } else {
        printf("String is not valid\n");
    }

    return 0;
}