//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define CHUNK_SIZE 512  // Size of each data chunk for recovery

// Function to read data safely
ssize_t safe_read(int fd, void *buf, size_t count) {
    ssize_t bytesRead; 
    size_t totalRead = 0;

    while (totalRead < count) {
        bytesRead = read(fd, buf + totalRead, count - totalRead);
        if (bytesRead < 1) {
            break;  // End of file or error
        }
        totalRead += bytesRead;
    }
    
    return totalRead;
}

// Function to recover lost data from a device
void recover_data(const char *device, const char *output_file) {
    int dev_fd = open(device, O_RDONLY);
    if (dev_fd < 0) {
        perror("Failed to open device");
        exit(EXIT_FAILURE);
    }

    FILE *out_fp = fopen(output_file, "wb");
    if (!out_fp) {
        perror("Failed to open output file");
        close(dev_fd);
        exit(EXIT_FAILURE);
    }

    char buffer[CHUNK_SIZE];
    ssize_t bytesRead;
    
    printf("Initiating recovery from %s...\n", device);
    while ((bytesRead = safe_read(dev_fd, buffer, CHUNK_SIZE)) > 0) {
        fwrite(buffer, 1, bytesRead, out_fp);
        printf("Recovered %zd bytes...\n", bytesRead);
    }

    if (bytesRead < 0) {
        perror("Error reading from device");
    } else {
        printf("Recovery process completed. Total bytes recovered: %zd\n", bytesRead);
    }

    fclose(out_fp);
    close(dev_fd);
}

// Function to display help text
void display_help() {
    printf("Data Recovery Tool v1.0\n");
    printf("Usage: recover <device> <output_file>\n");
    printf("Example: recover /dev/sda1 recovered_data.img\n");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_help();
        return EXIT_FAILURE;
    }

    recover_data(argv[1], argv[2]);
    return EXIT_SUCCESS;
}