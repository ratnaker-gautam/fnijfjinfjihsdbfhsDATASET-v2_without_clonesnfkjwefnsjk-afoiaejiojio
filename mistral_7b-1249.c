//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

char str1[MAX_LEN], str2[MAX_LEN];
int i, j;

void reverse(char *str, int start, int end) {
    char temp;
    for (; start < end; start++, end--) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
    }
}

void print_string(char *str) {
    for (i = 0; str[i] != '\0'; i++)
        putchar(str[i]);
    putchar('\n');
}

int is_palindrome(char *str, int len) {
    for (i = 0, j = len - 1; i < len / 2; i++, j--)
        if (str[i] != str[j])
            return 0;
    return 1;
}

int main() {
    printf("Enter first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0';

    printf("Enter second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0';

    if (strlen(str1) > MAX_LEN || strlen(str2) > MAX_LEN) {
        printf("Error: String length exceeds limit.\n");
        return 1;
    }

    if (strcmp(str1, str2) == 0) {
        printf("Both strings are identical.\n");
        reverse(str1, 0, strlen(str1) - 1);
        printf("First string reversed: ");
        print_string(str1);

        if (is_palindrome(str1, strlen(str1)))
            printf("First string is a palindrome.\n");
        else
            printf("First string is not a palindrome.\n");
    } else {
        printf("Both strings are different.\n");
    }

    return 0;
}