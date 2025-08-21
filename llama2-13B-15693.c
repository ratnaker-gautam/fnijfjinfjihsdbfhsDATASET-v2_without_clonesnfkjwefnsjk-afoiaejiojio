//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: secure
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LEN 1024

bool is_palindrome(const char *str) {
    size_t len = strlen(str);
    if (len <= 1) return true;

    size_t mid = len / 2;
    char left[mid];
    char right[len - mid];

    // split the string into two halves
    strcpy(left, str);
    strcpy(right, str + mid);

    // reverse the two halves
    reverse(left, mid);
    reverse(right, len - mid);

    // join the reversed halves back together
    char result[len];
    strcpy(result, left);
    strcat(result, right);

    return (strcmp(result, str) == 0);
}

void reverse(char *str, size_t len) {
    size_t i, j;
    char temp;

    for (i = 0; i < len / 2; i++) {
        j = len - i - 1;
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char str[] = "A man, a plan, a canal, Panama!";
    if (is_palindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}