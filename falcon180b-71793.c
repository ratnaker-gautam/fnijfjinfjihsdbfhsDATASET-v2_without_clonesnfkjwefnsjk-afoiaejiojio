//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_INPUT_LEN 1024

void sanitize_input(char *input) {
    int i, j;
    char clean_input[MAX_INPUT_LEN];
    char allowed_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}\\|;:'\",.<>/?";
    int allowed_chars_len = strlen(allowed_chars);

    // Initialize clean_input to empty string
    for (i = 0; i < MAX_INPUT_LEN; i++) {
        clean_input[i] = '\0';
    }

    // Copy input to clean_input and sanitize
    for (i = 0; i < strlen(input); i++) {
        if (strchr(allowed_chars, input[i])!= NULL) {
            clean_input[j] = input[i];
            j++;
        }
    }
    clean_input[j] = '\0';

    // Copy sanitized input back to input
    strcpy(input, clean_input);
}

int main() {
    char input[MAX_INPUT_LEN];
    char *token;
    int i;

    printf("Enter thy name, fair maiden:\n");
    fgets(input, MAX_INPUT_LEN, stdin);

    sanitize_input(input);

    printf("Thou art known as %s\n", input);

    token = strtok(input, " ");
    while (token!= NULL) {
        printf("A word from thee: %s\n", token);
        token = strtok(NULL, " ");
    }

    return 0;
}