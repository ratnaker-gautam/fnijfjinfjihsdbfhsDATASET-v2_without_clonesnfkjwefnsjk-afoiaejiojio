//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LEN 1024

void print_string(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        printf("%c", str[i]);
    }
}

void reverse_string(char *str) {
    int i, j, temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char str[] = "This is a sample string";
    print_string(str);

    reverse_string(str);
    print_string(str);

    char *sub_str = "sample";
    char *new_str = strstr(str, sub_str);
    if (new_str) {
        printf("Found substring %s at position %d\n", sub_str, new_str - str);
    } else {
        printf("Substring not found\n");
    }

    char *str1 = "Hello, World!";
    char *str2 = "World!";
    char *result = strstr(str1, str2);
    if (result) {
        printf("Found substring %s at position %d\n", str2, result - str1);
    } else {
        printf("Substring not found\n");
    }

    char *num_str = "1234567890";
    char *exp_str = "12345678901234567890";
    char *res = strpbrk(num_str, exp_str);
    if (res) {
        printf("Found pattern %s at position %d\n", exp_str, res - num_str);
    } else {
        printf("Pattern not found\n");
    }

    return 0;
}