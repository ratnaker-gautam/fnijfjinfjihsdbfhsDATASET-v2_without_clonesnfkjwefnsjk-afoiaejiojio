//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: active
#include <stdio.h>
#include <string.h>

#define MAX_STR_LEN 50

int main() {
    char str[MAX_STR_LEN];
    char *p, *q;

    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Convert the string to uppercase
    for (p = str; *p != '\0'; p++) {
        *p = toupper(*p);
    }

    // Remove leading and trailing spaces
    p = str;
    while (*p == ' ') {
        p++;
    }
    q = p;
    while (*q != ' ' && *q != '\0') {
        q++;
    }
    *q = '\0';

    // Reverse the string
    q = str;
    p = q + strlen(q) - 1;
    while (p > q) {
        swap(p, q);
        p--;
    }

    // Remove duplicate consecutive characters
    for (p = str; *p != '\0'; p++) {
        if (*p == *(p + 1)) {
            *p = '\0';
        }
    }

    // Print the modified string
    printf("The modified string is: %s\n", str);

    return 0;
}

void swap(char *p, char *q) {
    char temp = *p;
    *p = *q;
    *q = temp;
}