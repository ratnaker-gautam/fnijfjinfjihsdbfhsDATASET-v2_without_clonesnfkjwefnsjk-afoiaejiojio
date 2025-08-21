//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>

#define MAX_STRLEN 1024
#define MAP_SIZE 1024

int main(void) {
    char *map_addr = NULL;
    char *filename = "example.txt";
    size_t file_size = 0;
    off_t offset = 0;

    // Create a file with some random content
    FILE *file = fopen(filename, "w");
    for (size_t i = 0; i < MAX_STRLEN; i++) {
        char c = 'a' + (rand() % 26);
        fputc(c, file);
    }
    fclose(file);

    // Mmap the file into memory
    map_addr = mmap(NULL, MAP_SIZE, PROT_READ | PROT_WRITE, MAP_FILE | MAP_PRIVATE, fileno(file), 0);
    if (map_addr == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }

    // Set the file size and offset
    file_size = ftell(file);
    offset = rand() % file_size;

    // Randomly permute the file content
    for (size_t i = 0; i < file_size; i++) {
        size_t j = rand() % file_size;
        char temp = map_addr[i];
        map_addr[i] = map_addr[j];
        map_addr[j] = temp;
    }

    // Seek to the random offset
    lseek(fileno(file), offset, SEEK_SET);

    // Write the permuted content to a new file
    FILE *new_file = fopen("new_file.txt", "w");
    fwrite(map_addr, 1, file_size, new_file);
    fclose(new_file);

    // Unmap the file from memory
    munmap(map_addr, MAP_SIZE);

    return 0;
}