//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

void print_reverse(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        temp = str[i];
        str[i] = str[strlen(str) - i - 1];
        str[strlen(str) - i - 1] = temp;
    }
}

void print_rot13(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        temp = str[i];
        if (temp >= 'a' && temp <= 'z') {
            temp = temp + 13;
        } else if (temp >= 'A' && temp <= 'Z') {
            temp = temp + 13 - 'A';
        }
        str[i] = temp;
    }
}

void print_anagram(char *str) {
    int i, j, k;
    char temp[20];

    for (i = 0; i < strlen(str); i++) {
        temp[i] = str[i];
    }
    temp[i] = '\0';

    for (j = 0; j < strlen(str); j++) {
        for (k = j + 1; k < strlen(str); k++) {
            if (str[j] > str[k]) {
                char temp2[20];
                strcpy(temp2, str + j);
                strcpy(str + j, str + k);
                strcpy(str + k, temp2);
            }
        }
    }
}

int main() {
    char str[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    print_reverse(str);
    print_rot13(str);
    print_anagram(str);

    return 0;
}