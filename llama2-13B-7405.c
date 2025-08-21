//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_STR_LEN 1024
#define STR_LEN (sizeof("hello world") - 1)

void str_reverse(char *s) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(s) - 1; i < j; i++, j--) {
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
    }
}

void str_sort(char *s) {
    int i, j, k;
    char temp;

    for (i = 0; i < strlen(s); i++) {
        for (j = i + 1; j < strlen(s); j++) {
            if (s[i] > s[j]) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
}

void str_rot13(char *s) {
    int i;
    for (i = 0; i < strlen(s); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = (s[i] + 13) % 26;
        }
    }
}

int main() {
    char str[MAX_STR_LEN];
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Reverse the string
    str_reverse(str);
    printf("Reversed string: %s\n", str);

    // Sort the string
    str_sort(str);
    printf("Sorted string: %s\n", str);

    // Rotate the string 13 positions
    str_rot13(str);
    printf("Rotated string: %s\n", str);

    return 0;
}