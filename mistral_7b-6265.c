//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 100

void reverse(char *str, int start, int end) {
    char temp;
    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

void print_array(char str[MAX_SIZE]) {
    for (int i = 0; i < strlen(str); i++) {
        printf("%c", str[i]);
    }
    printf("\n");
}

int main() {
    char input[MAX_SIZE];
    char reverse_input[MAX_SIZE];
    int length;

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    length = strlen(input);

    strcpy(reverse_input, input);

    reverse(reverse_input, 0, length - 1);

    printf("Original string: ");
    print_array(input);

    printf("Reversed string: ");
    print_array(reverse_input);

    if (strcmp(input, reverse_input) == 0) {
        printf("The given string is a palindrome.\n");
    } else {
        printf("The given string is not a palindrome.\n");
    }

    return 0;
}