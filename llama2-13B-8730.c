//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 1024
#define MAGIC_CHAR '!'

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

void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        j = strlen(str) - i - 1;
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void capitalize_string(char *str) {
    int i;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        temp = tolower(str[i]);
        str[i] = toupper(temp);
    }
}

void concat_strings(char *str1, char *str2) {
    int i, j;
    char temp[MAX_STR_LEN];

    for (i = 0; i < strlen(str1); i++) {
        temp[i] = str1[i];
    }
    for (i = 0; i < strlen(str2); i++) {
        temp[i + strlen(str1)] = str2[i];
    }
    strcpy(str1, temp);
}

void print_string(char *str) {
    int i;

    for (i = 0; i < strlen(str); i++) {
        printf("%c", str[i]);
    }
    printf("\n");
}

int main() {
    char str1[] = "Hello, world!";
    char str2[] = "This is a test.";
    char str3[MAX_STR_LEN];
    int i;

    // Shuffle the string
    shuffle_string(str1);

    // Reverse the string
    reverse_string(str1);

    // Capitalize the string
    capitalize_string(str1);

    // Concatenate the strings
    concat_strings(str1, str2);

    // Print the resulting string
    print_string(str3);

    return 0;
}