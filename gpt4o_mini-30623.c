//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define MAX_DATA_LENGTH 1024

typedef struct {
    int blockNumber;
    char data[BLOCK_SIZE];
} DataBlock;

void recover_files(const char *filename, const char *output_dir);
void write_recovered_file(const char *filepath, const char *data, size_t size);
void print_help();

int main(int argc, char *argv[])
{
    if (argc != 3) {
        print_help();
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_dir = argv[2];

    recover_files(input_file, output_dir);

    return EXIT_SUCCESS;
}

void recover_files(const char *filename, const char *output_dir)
{
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    DataBlock block;
    size_t block_counter = 0;
    int bytesRead;

    // Create output directory if it doesn't exist
    char command[MAX_DATA_LENGTH];
    snprintf(command, sizeof(command), "mkdir -p %s", output_dir);
    system(command);
    
    while ((bytesRead = read(fd, &block, sizeof(DataBlock))) > 0) {
        if (bytesRead < sizeof(DataBlock)) {
            printf("Warning: Incomplete block read at block number: %d\n", block.blockNumber);
            break;
        }

        // Simulate file recovery process
        char output_file[MAX_DATA_LENGTH];
        snprintf(output_file, sizeof(output_file), "%s/recovered_file_%d.txt", output_dir, block.blockNumber);
        write_recovered_file(output_file, block.data, BLOCK_SIZE);
        block_counter++;
    }

    if (bytesRead == -1) {
        perror("Error reading file");
    }

    close(fd);
    printf("Recovery complete. Recovered %zu files to directory: %s\n", block_counter, output_dir);
}

void write_recovered_file(const char *filepath, const char *data, size_t size)
{
    int fd = open(filepath, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        perror("Error creating output file");
        return;
    }

    ssize_t bytesWritten = write(fd, data, size);
    if (bytesWritten == -1) {
        perror("Error writing to output file");
    }

    close(fd);
}

void print_help()
{
    printf("Usage: data_recovery <input_file> <output_directory>\n");
    printf("Recover files from a binary data file and save them to a specified directory.\n");
    printf("Example: data_recovery corrupted_data.bin recovered_files/\n");
}