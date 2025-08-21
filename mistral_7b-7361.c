//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_LEN 1000

void reverse_string(char *str, int start, int end) {
    char temp;
    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int is_palindrome(char *str) {
    int len = strlen(str);
    if (len <= 1) {
        return 1;
    }

    reverse_string(str, 0, len - 1);

    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i]) != tolower(str[len - i - 1])) {
            return 0;
        }
    }

    return 1;
}

void generate_random_string(char *str, int len) {
    for (int i = 0; i < len; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[len] = '\0';
}

int main() {
    srand(time(NULL));
    char str[MAX_LEN];
    int len;

    do {
        len = rand() % MAX_LEN + 1;
        generate_random_string(str, len);
        printf("Random string: %s\n", str);
    } while (!is_palindrome(str));

    printf("Palindrome found: %s\n", str);

    return 0;
}