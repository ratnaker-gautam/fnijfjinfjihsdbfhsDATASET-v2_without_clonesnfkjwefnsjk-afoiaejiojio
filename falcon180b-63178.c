//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1000

int main(int argc, char *argv[]) {
    char input[MAX_INPUT_LENGTH];
    int input_length;
    int i;

    printf("Enter some text: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input_length = strlen(input);

    // Remove leading/trailing whitespace
    for (i = 0; i < input_length; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            input_length--;
        }
    }

    // Remove non-printable characters
    for (i = 0; i < input_length; i++) {
        if (!isprint(input[i])) {
            input[i] = '\0';
            input_length--;
        }
    }

    // Remove HTML tags
    char *tag_start = strstr(input, "<");
    char *tag_end = strstr(input, ">");
    while (tag_start && tag_end) {
        tag_start++;
        tag_end++;
        while (tag_end < tag_start) {
            tag_end = strstr(tag_end, "<");
        }
        memmove(tag_start, tag_end, strlen(tag_end) - (tag_end - tag_start));
        input_length -= (tag_end - tag_start);
    }

    // Remove excess whitespace
    for (i = 0; i < input_length; i++) {
        if (isspace(input[i])) {
            memmove(&input[i], &input[i+1], strlen(input) - i - 1);
            input_length--;
        }
    }

    // Remove leading/trailing whitespace again
    for (i = 0; i < input_length; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            input_length--;
        }
    }

    if (input_length == 0) {
        printf("No input left after sanitization.\n");
    } else {
        printf("Sanitized input: %s\n", input);
    }

    return 0;
}