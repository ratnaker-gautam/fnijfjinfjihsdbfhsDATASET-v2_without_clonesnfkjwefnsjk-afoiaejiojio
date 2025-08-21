//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>

#define MAX_FILE_SIZE 1000000
#define BUFFER_SIZE 1024

int main() {
    // Example 1: Reading a File Line by Line

    char line[BUFFER_SIZE];
    FILE *file = fopen("example.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, BUFFER_SIZE, file) != NULL) {
        printf("%s\n", line);
    }

    fclose(file);

    // Example 2: Reading a File in Chunks

    char *buffer = malloc(BUFFER_SIZE);
    size_t bytes_read = 0;
    size_t total_bytes = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        printf("%s\n", buffer);
        total_bytes += bytes_read;
    }

    free(buffer);
    fclose(file);

    // Example 3: Writing to a File

    file = fopen("example.txt", "w");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char *message = "Hello, world!";
    size_t message_len = strlen(message);

    fwrite(message, 1, message_len, file);

    fclose(file);

    // Example 4: Seeking and Telling

    file = fopen("example.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 10, SEEK_SET);
    int position = ftell(file);
    printf("Current position: %d\n", position);

    fseek(file, 0, SEEK_END);
    position = ftell(file);
    printf("End position: %d\n", position);

    fclose(file);

    return 0;
}