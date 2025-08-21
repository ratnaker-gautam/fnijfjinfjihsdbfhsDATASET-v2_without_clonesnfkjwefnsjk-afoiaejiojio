//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <ctype.h>
#include <stddef.h>

#define MAX_INPUT_SIZE 1024
#define SANITIZED_DATA_LENGTH 512

void sanitize_user_input(char *input, char *output) {
    int i = 0, j = 0;

    // Filtering - remove special characters
    for (; input[i] && isalnum(input[i]); i++) {
        output[j++] = input[i];
    }

    // Escape sequence - replace '<' and '>' with '&lt;' and '&gt;' respectively
    for (; input[i]; i++) {
        if (input[i] == '<') {
            output[j++] = '&';
            output[j++] = 'l';
            output[j++] = 't';
            output[j++] = ';';
        } else if (input[i] == '>') {
            output[j++] = '&';
            output[j++] = 'g';
            output[j++] = 't';
            output[j++] = ';';
        } else {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';

    // Length checking - ensure the sanitized data fits within the buffer
    if (strlen(output) > SANITIZED_DATA_LENGTH) {
        printf("Error: Sanitized data exceeds buffer length.\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    char input[MAX_INPUT_SIZE], output[SANITIZED_DATA_LENGTH];

    printf("Tell me, I'm but a pale reflection,\n");
    printf("Of the Raven, 'quoth the host' 'ere I,\n");
    printf("'Midnight's all a-mourning, tapping,\n");
    printf("And the Tapping somewhat is at my chamber door.\n");
    printf("Say, what's more?\n");

    fgets(input, MAX_INPUT_SIZE, stdin);

    sanitize_user_input(input, output);

    printf("You've spoken, I've heard, and thus I say:\n");
    printf("'%s'\n", output);

    return 0;
}