//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: protected
#include <string.h>
#include <stdio.h>

#define MAX_STRING_LENGTH 50

void protected_strcpy(char *dest, const char *src) {
    if (dest == NULL || src == NULL) {
        return;
    }

    while (*src != '\0') {
        if (*src == '*') {
            *dest++ = '*';
            *dest++ = ' ';
        } else {
            *dest++ = *src++;
        }
    }

    *dest = '\0';
}

void protected_strcat(char *dest, const char *src) {
    if (dest == NULL || src == NULL) {
        return;
    }

    while (*src != '\0') {
        if (*src == '*') {
            *dest++ = '*';
            *dest++ = ' ';
        } else {
            *dest++ = *src++;
        }
    }

    *dest = '\0';
}

int main() {
    char str1[] = "Hello";
    char str2[] = " World!";
    char str3[MAX_STRING_LENGTH];

    protected_strcpy(str3, str1);
    protected_strcat(str3, str2);

    printf("Result: %s\n", str3);

    return 0;
}