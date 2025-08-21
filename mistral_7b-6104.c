//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define BUFFER_SIZE 1024
#define INPUT_SIZE 50

typedef struct {
    char data[INPUT_SIZE];
    int index;
} InputBuffer;

InputBuffer input_buffer;

void sanitize_input(void) {
    char c;
    int i = 0;

    memset(input_buffer.data, 0, INPUT_SIZE);
    input_buffer.index = 0;

    printf("Enter your input (max %d characters): ", INPUT_SIZE);
    fflush(stdout);

    while (1) {
        c = getchar();

        if (c == '\n' || c == EOF || input_buffer.index >= INPUT_SIZE - 1) {
            if (input_buffer.index > 0) {
                printf("\nYou entered: %s\n", input_buffer.data);
                sanitize_input();
                return;
            }
            break;
        }

        if (c >= ' ' && c <= '~') { // only allow alphanumeric and whitespace characters
            input_buffer.data[i++] = c;
            input_buffer.index++;
        }
    }
}

int main(void) {
    char *input;
    size_t size;
    void *shm;

    if ((shm = mmap(NULL, BUFFER_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANON, -1, 0)) == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    while (1) {
        sanitize_input();

        if (input_buffer.index > 0) {
            size = strlen(input_buffer.data) + 1;
            input = mmap(shm, size, PROT_READ | PROT_WRITE, MAP_SHARED, -1, 0);

            if (input == MAP_FAILED) {
                perror("mmap");
                munmap(shm, BUFFER_SIZE);
                continue;
            }

            strcpy(input, input_buffer.data);
            munmap(shm, BUFFER_SIZE);

            printf("\nYour sanitized input: %s\n", input);
            free(input);
        }
    }

    munmap(shm, BUFFER_SIZE);
    return 0;
}