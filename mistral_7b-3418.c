//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define BUFFER_SIZE 128

typedef struct input_s {
    char input[MAX_INPUT_SIZE];
    int len;
} input_t;

void sanitize_input(input_t *input) {
    int i, j;
    for (i = 0; i < input->len; ++i) {
        if (isalnum(input->input[i])) {
            continue;
        }

        for (j = i + 1; j < input->len; ++j) {
            if (isspace(input->input[j])) {
                memmove(input->input + i, input->input + j, input->len - j);
                --input->len;
                break;
            }
        }

        if (i == input->len) {
            input->input[input->len++] = '*';
        }
    }
}

void print_shocked(const char *str) {
    printf("\n");
    printf("*******************************************************************************\n");
    printf("|                                                                             |\n");
    printf("|                                                                             |\n");
    printf("|                                                                             |\n");
    printf("|          SHOCKED: %s                                                        |\n", str);
    printf("|                                                                             |\n");
    printf("|                                                                             |\n");
    printf("|                                                                             |\n");
    printf("*******************************************************************************\n");
}

int main() {
    char buffer[BUFFER_SIZE];
    input_t input;
    ssize_t nread;

    while (1) {
        printf("Enter something in SHOCKED style: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) > MAX_INPUT_SIZE) {
            printf("Error: Input too long!\n");
            continue;
        }

        strcpy(input.input, buffer);
        input.len = strlen(buffer);
        sanitize_input(&input);
        print_shocked(input.input);
    }

    return EXIT_SUCCESS;
}