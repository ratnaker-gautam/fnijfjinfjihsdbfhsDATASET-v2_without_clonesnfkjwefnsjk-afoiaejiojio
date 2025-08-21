//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STRING_LEN 50

void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void shuffle_string(char *str) {
    int i, j, k;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        j = rand() % strlen(str);
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void capitalize_string(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 'a' + 'A';
        }
    }
}

int main() {
    char str[] = "Hello, World!";
    printf("Original string: %s\n", str);

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Shuffle the string
    shuffle_string(str);
    printf("Shuffled string: %s\n", str);

    // Capitalize the string
    capitalize_string(str);
    printf("Capitalized string: %s\n", str);

    return 0;
}