//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

unsigned long calculate_checksum(const char *buffer, size_t length) {
    unsigned long checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned char)buffer[i];
    }
    return checksum;
}

void calculate_checksum_for_file(const char *file_path) {
    FILE *file = fopen(file_path, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char *buffer = (char *)malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("Failed to allocate memory");
        fclose(file);
        return;
    }

    unsigned long total_checksum = 0;
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) != 0) {
        total_checksum += calculate_checksum(buffer, bytes_read);
    }

    free(buffer);
    fclose(file);

    printf("Checksum for file '%s': %lu\n", file_path, total_checksum);
}

void interactive_mode() {
    char file_path[256];

    while (1) {
        printf("Enter the file path to calculate its checksum (or type 'exit' to quit): ");
        fgets(file_path, sizeof(file_path), stdin);
        file_path[strcspn(file_path, "\n")] = 0;

        if (strcmp(file_path, "exit") == 0) {
            break;
        }

        calculate_checksum_for_file(file_path);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Checksum Calculator\n");
        printf("Usage: %s <file_path> [file_path2 ...]\n", argv[0]);
        printf("Or enter 'interactive' for interactive mode.\n");
        
        char mode[10];
        printf("Choose mode (interactive/exit): ");
        fgets(mode, sizeof(mode), stdin);
        mode[strcspn(mode, "\n")] = 0;

        if (strcmp(mode, "interactive") == 0) {
            interactive_mode();
        } else {
            printf("Exiting program.\n");
        }
        
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        calculate_checksum_for_file(argv[i]);
    }

    return 0;
}