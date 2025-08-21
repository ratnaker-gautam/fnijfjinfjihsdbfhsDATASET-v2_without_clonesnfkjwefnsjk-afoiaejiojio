//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STRINGS 5
#define MAX_LENGTH 100

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void remove_spaces(char *str) {
    char *new_str = (char *)malloc(strlen(str) + 1);
    int i = 0, j = 0;
    while (str[i] != '\0') {
        if (str[i] != ' ') {
            new_str[j++] = str[i];
        }
        i++;
    }
    new_str[j] = '\0';
    strcpy(str, new_str);
    free(new_str);
}

void print_string(char *str) {
    printf("%s\n", str);
}

int main() {
    char strings[MAX_STRINGS][MAX_LENGTH];

    printf("Enter %d strings (less than %d characters each): \n", MAX_STRINGS, MAX_LENGTH);
    for (int i = 0; i < MAX_STRINGS; i++) {
        fgets(strings[i], sizeof(strings[i]), stdin);
        strings[i][strcspn(strings[i], "\n")] = '\0';
    }

    printf("\nOriginal Strings:\n");
    for (int i = 0; i < MAX_STRINGS; i++) {
        print_string(strings[i]);
    }

    printf("\nReversed Strings:\n");
    for (int i = 0; i < MAX_STRINGS; i++) {
        reverse_string(strings[i]);
        print_string(strings[i]);
    }

    printf("\nStrings with spaces removed:\n");
    for (int i = 0; i < MAX_STRINGS; i++) {
        remove_spaces(strings[i]);
        print_string(strings[i]);
    }

    return 0;
}