//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define MAX_FILENAME 256

void display_help() {
    printf("Data Recovery Tool\n");
    printf("Usage: ./data_recovery <device> <output_directory>\n");
    printf("Example: ./data_recovery /dev/sda1 ./recovery_output\n");
}

int create_output_directory(const char *output_dir) {
    int status = mkdir(output_dir, 0777);
    if (status == -1) {
        perror("Error creating directory");
        return -1;
    }
    return 0;
}

void recover_data(int file_descriptor, const char *output_dir) {
    char block[BLOCK_SIZE];
    int block_number = 0;
    ssize_t bytesRead;

    while ((bytesRead = read(file_descriptor, block, BLOCK_SIZE)) > 0) {
        char output_file[MAX_FILENAME];
        snprintf(output_file, sizeof(output_file), "%s/recovered_block_%d.bin", output_dir, block_number);
        
        FILE *output_fp = fopen(output_file, "wb");
        if (!output_fp) {
            perror("Error opening output file");
            break;
        }

        fwrite(block, 1, bytesRead, output_fp);
        fclose(output_fp);
        printf("Recovered block %d to %s\n", block_number, output_file);
        block_number++;
    }

    if (bytesRead == -1) {
        perror("Error reading device");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Invalid number of arguments\n");
        display_help();
        return EXIT_FAILURE;
    }

    const char *device = argv[1];
    const char *output_directory = argv[2];

    printf("Welcome to the Data Recovery Tool!\n");
    
    int device_fd = open(device, O_RDONLY);
    if (device_fd == -1) {
        perror("Error opening device");
        return EXIT_FAILURE;
    }
    
    if (create_output_directory(output_directory) == -1) {
        close(device_fd);
        return EXIT_FAILURE;
    }

    printf("Successfully opened %s for recovery\n", device);
    recover_data(device_fd, output_directory);

    close(device_fd);
    printf("Data recovery complete. All recovered data is saved in %s.\n", output_directory);
    
    return EXIT_SUCCESS;
}