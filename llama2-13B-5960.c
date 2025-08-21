//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024

void print_string(const char *str) {
    printf("%s\n", str);
}

void swap_case(char *str) {
    int i, j;
    char temp;

    for (i = 0; str[i] != '\0'; i++) {
        temp = str[i];
        if (islower(temp)) {
            str[i] = toupper(temp);
        } else if (isupper(temp)) {
            str[i] = tolower(temp);
        }
    }
}

void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char str[] = "This is a sample string";
    char *p = str;

    // Example 1: Swap case of the string
    print_string(str);
    swap_case(p);
    print_string(p);

    // Example 2: Reverse the string
    print_string(str);
    reverse_string(p);
    print_string(p);

    return 0;
}