//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

void swap_case(char *str) {
    char *p = str;
    while (*p) {
        if (*p >= 'a' && *p <= 'z') {
            *p = *p - 'a' + 'A';
        } else if (*p >= 'A' && *p <= 'Z') {
            *p = *p - 'A' + 'a';
        }
        p++;
    }
}

void reverse_and_print(char *str) {
    char *p = str;
    char *q = NULL;
    while (*p) {
        if (q == NULL) {
            q = p;
        } else {
            *q = *p;
            q++;
        }
        p++;
    }
    printf("Reversed string: %s\n", q);
}

void print_random_string(char *str, int len) {
    int i, j;
    for (i = 0; i < len; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    printf("Random string: %s\n", str);
}

int main() {
    char str[MAX_LENGTH];
    int len;

    // Example 1: Swap case
    printf("Swap case example:\n");
    strcpy(str, "hello");
    swap_case(str);
    printf("Swapped string: %s\n", str);

    // Example 2: Reverse and print
    printf("Reverse and print example:\n");
    strcpy(str, "hello");
    reverse_and_print(str);

    // Example 3: Print random string
    printf("Print random string example:\n");
    len = rand() % 10 + 1;
    print_random_string(str, len);

    return 0;
}