//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define FILE_SIGNATURE ".restored"

void print_artistic_intro() {
    printf("=================================================\n");
    printf("      🌱 Data Recovery Tool v1.0 🌱\n");
    printf("=================================================\n");
    printf("    Lost your files? Let us bring them back! 🎉\n");
    printf("=================================================\n");
}

void show_file_info(const char* filename, int size) {
    printf("Retrieving Info - 📄: %s | Size - 📏: %d bytes\n", filename, size);
}

void append_to_file(const char* filename, char* data, int size) {
    FILE* file = fopen(filename, "ab");
    if (file == NULL) {
        perror("Error opening file for appending");
        return;
    }
    
    fwrite(data, sizeof(char), size, file);
    fclose(file);
    printf("✨ Appended data to %s successfully!\n", filename);
}

int recover_data(const char* device_path, const char* output_path) {
    int device = open(device_path, O_RDONLY);
    if (device < 0) {
        perror("Failed to open device");
        return -1;
    }

    char buffer[BLOCK_SIZE];
    int bytesRead;
    int fileCount = 0;

    while ((bytesRead = read(device, buffer, BLOCK_SIZE)) > 0) {
        // Simulate a condition where we recognize recoverable data
        if (buffer[0] != '\0') {
            char filename[256];
            sprintf(filename, "%s_%03d%s", output_path, fileCount++, FILE_SIGNATURE);
            show_file_info(filename, bytesRead);
            append_to_file(filename, buffer, bytesRead);
        }
    }

    if (bytesRead < 0) {
        perror("Error while reading device");
    }

    close(device);
    return 0;
}

int main(int argc, char* argv[]) {
    print_artistic_intro();

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <device_path> <output_dir>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char* device_path = argv[1];
    const char* output_path = argv[2];

    if (access(output_path, F_OK) == -1) {
        mkdir(output_path, 0755);
        printf("Created directory: %s\n", output_path);
    }

    if (recover_data(device_path, output_path) == -1) {
        fprintf(stderr, "Data recovery failed. Please check the device.\n");
        return EXIT_FAILURE;
    }

    printf("🎉 Recovery Process Complete! Check your files.\n");
    printf("=================================================\n");
    return EXIT_SUCCESS;
}