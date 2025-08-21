//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 1024

bool is_valid_input(char *input) {
    int i = 0;
    while (input[i]!= '\0') {
        if (!isalnum(input[i])) {
            return false;
        }
        i++;
    }
    return true;
}

void sanitize_input(char *input) {
    int i = 0;
    while (input[i]!= '\0') {
        if (!isalnum(input[i])) {
            input[i] = '\0';
        }
        i++;
    }
}

void *thread_sanitize_input(void *input_str) {
    char *input = (char *) input_str;
    sanitize_input(input);
    return NULL;
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a string: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    if (is_valid_input(input)) {
        printf("Valid input.\n");
    } else {
        printf("Invalid input.\n");
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, thread_sanitize_input, input);
    pthread_join(thread_id, NULL);

    printf("Sanitized input: %s\n", input);

    return 0;
}