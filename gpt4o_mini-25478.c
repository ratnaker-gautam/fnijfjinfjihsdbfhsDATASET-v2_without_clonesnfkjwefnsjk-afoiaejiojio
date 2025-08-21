//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define RECOVERY_BLOCKS 100

void recover_data(const char *device_path, const char *output_file) {
    int device_fd = open(device_path, O_RDONLY);
    if (device_fd < 0) {
        perror("Failed to open device");
        exit(EXIT_FAILURE);
    }

    FILE *output_fd = fopen(output_file, "wb");
    if (!output_fd) {
        perror("Failed to create output file");
        close(device_fd);
        exit(EXIT_FAILURE);
    }

    char buffer[BLOCK_SIZE];
    ssize_t bytes_read;
    printf("Starting the recovery process...\n");
    
    for (int i = 0; i < RECOVERY_BLOCKS; i++) {
        bytes_read = read(device_fd, buffer, BLOCK_SIZE);
        if (bytes_read < 0) {
            perror("Failed to read data from device");
            break;
        } else if (bytes_read == 0) {
            printf("No more data to read from device.\n");
            break;
        }
        
        fwrite(buffer, 1, bytes_read, output_fd);
        printf("Recovered block %d\n", i + 1);
    }

    printf("Data recovery complete. %d blocks recovered.\n", RECOVERY_BLOCKS);
    fclose(output_fd);
    close(device_fd);
}

void display_usage(const char *program_name) {
    printf("Usage: %s <device_path> <output_file>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *device_path = argv[1];
    const char *output_file = argv[2];

    recover_data(device_path, output_file);

    return EXIT_SUCCESS;
}