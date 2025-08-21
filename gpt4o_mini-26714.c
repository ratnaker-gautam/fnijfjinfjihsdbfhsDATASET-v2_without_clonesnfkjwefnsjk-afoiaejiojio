//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define SECTOR_SIZE 512
#define MAX_RECOVERED_FILES 100

typedef struct {
    char file_name[32];
    char file_type[10];
    size_t file_size;
} FileRecord;

void printHelp() {
    printf("Usage: data_recovery_tool <device-file> <output-directory>\n");
    printf("Example: ./data_recovery_tool /dev/sda1 ./recovered_files\n");
}

int isValidDevice(char *device) {
    return access(device, F_OK) != -1;
}

void recoverFiles(const char *device, const char *output_dir) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        perror("Error opening device");
        return;
    }
    
    char buffer[SECTOR_SIZE];
    FileRecord recovered_files[MAX_RECOVERED_FILES];
    int file_count = 0;

    // Example magic number for recovery
    const char *magic_number = "RECOVERY";
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, SECTOR_SIZE)) > 0) {
        if (strstr(buffer, magic_number) != NULL) {
            if (file_count >= MAX_RECOVERED_FILES) {
                printf("Maximum file recovery limit reached.\n");
                break;
            }
            strncpy(recovered_files[file_count].file_name, buffer + 16, 32);
            strncpy(recovered_files[file_count].file_type, buffer + 48, 10);
            recovered_files[file_count].file_size = *(size_t*)(buffer + 58); 
            file_count++;
        }
    }

    if (bytes_read < 0) {
        perror("Error reading device");
    }

    close(fd);

    // Create output directory if it doesn't exist
    char command[256];
    snprintf(command, sizeof(command), "mkdir -p %s", output_dir);
    system(command);

    // Save recovered files information
    for (int i = 0; i < file_count; i++) {
        char output_file_path[256];
        snprintf(output_file_path, sizeof(output_file_path), "%s/%s.%s", output_dir, 
                 recovered_files[i].file_name, recovered_files[i].file_type);

        // Here we would ideally copy the actual data of the file
        // Instead, we will just simulate it by writing their names and sizes to a text file
        FILE *output_file = fopen(output_file_path, "w");
        if (output_file) {
            fprintf(output_file, "Recovered File: %s\n", recovered_files[i].file_name);
            fprintf(output_file, "File Type: %s\n", recovered_files[i].file_type);
            fprintf(output_file, "File Size: %zu bytes\n", recovered_files[i].file_size);
            fclose(output_file);
            printf("Recovered: %s\n", output_file_path);
        } else {
            perror("Error creating output file");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printHelp();
        return EXIT_FAILURE;
    }

    char *device = argv[1];
    char *output_dir = argv[2];

    if (!isValidDevice(device)) {
        fprintf(stderr, "Invalid device file: %s\n", device);
        return EXIT_FAILURE;
    }

    recoverFiles(device, output_dir);

    return EXIT_SUCCESS;
}