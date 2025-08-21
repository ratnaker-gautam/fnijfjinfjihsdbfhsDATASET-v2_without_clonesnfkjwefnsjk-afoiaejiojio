//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void print_string_left_aligned(char *str, int width) {
    int len = strlen(str);
    int pad = width - len;
    if (pad > 0) {
        for (int i = 0; i < pad; i++) {
            printf("%c", ' ');
        }
    }
    printf("%s", str);
}

void print_string_right_aligned(char *str, int width) {
    int len = strlen(str);
    int pad = width - len;
    if (pad > 0) {
        for (int i = 0; i < pad; i++) {
            printf("%c", ' ');
        }
    }
    printf("%s", str);

    for (int i = 0; i < (width - len) / 2; i++) {
        printf("%c", ' ');
    }
    printf("%s", str);
}

int main() {
    char str[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    reverse_string(str);

    printf("\nReversed string: ");
    print_string_left_aligned(str, 20);

    printf("\nOriginal string: ");
    print_string_right_aligned(str, 20);

    return 0;
}