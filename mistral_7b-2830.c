//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024
#define SANITIZED_BUFFER_SIZE (1024 + sizeof(size_t))

typedef struct {
    size_t length;
    char data[SANITIZED_BUFFER_SIZE];
} sanitized_string_t;

sanitized_string_t sanitize_string(const char *input) {
    sanitized_string_t sanitized;
    size_t i;

    if (strlen(input) > MAX_INPUT_LENGTH) {
        fprintf(stderr, "Input too long\n");
        exit(EXIT_FAILURE);
    }

    sanitized.length = strlen(input);
    memcpy(sanitized.data, input, sanitized.length + 1);

    for (i = 0; i < sanitized.length; ++i) {
        if (!isalnum(sanitized.data[i])) {
            sanitized.data[i] = '_';
        }
    }

    sanitized.data[sanitized.length] = '\0';

    return sanitized;
}

int main(void) {
    char *prompt = "Enter something nice: ";
    sanitized_string_t user_input;
    int fd;

    printf("%s", prompt);
    fflush(stdout);

    fd = open("/dev/tty", O_RDONLY);
    read(fd, user_input.data, MAX_INPUT_LENGTH);
    close(fd);

    user_input = sanitize_string(user_input.data);

    printf("Thank you for your kind input: %.*s\n", (int)user_input.length, user_input.data);

    munmap((void *)user_input.data, SANITIZED_BUFFER_SIZE);

    return EXIT_SUCCESS;
}