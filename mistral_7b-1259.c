//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: scientific
#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100

void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void print_array(char arr[]) {
    for (int i = 0; arr[i] != '\0'; i++) {
        printf("%c", arr[i]);
    }
    printf("\n");
}

void string_concatenate(char *dest, char *src1, char *src2) {
    int len1 = strlen(src1);
    int len2 = strlen(src2);

    strcpy(dest, src1);
    strcat(dest, src2);

    for (int i = len1; i < (len1 + len2); i++) {
        dest[i] = src2[i - len1];
    }
}

void main() {
    char str1[MAX_SIZE] = "Hello, World!";
    char str2[MAX_SIZE] = "Welcome to C programming!";
    char str3[MAX_SIZE];

    printf("Original strings:\n");
    print_array(str1);
    print_array(str2);

    reverse_string(str1);
    printf("Reversed string 1: ");
    print_array(str1);

    reverse_string(str2);
    printf("Reversed string 2: ");
    print_array(str2);

    string_concatenate(str3, str1, str2);
    printf("Concatenated strings: ");
    print_array(str3);
}