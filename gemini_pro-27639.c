//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: enthusiastic
// Behold the File Backup Extravaganza! 🛡️✨

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Our trusty backup function ready to save the day! 💪
int backup_file(char *src, char *dest) {
    FILE *source, *destination;
    int bytes_read, bytes_written;
    char buffer[1024];

    // Open the source file, the one we want to protect!
    source = fopen(src, "rb");
    if (!source) {
        perror("File not found!");
        return -1;
    }

    // Create the destination file, the savior of our data!
    destination = fopen(dest, "wb");
    if (!destination) {
        perror("Backup file creation failed!");
        fclose(source);
        return -1;
    }

    // Time to copy the data, byte by byte, like a determined ant! 🐜
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        bytes_written = fwrite(buffer, 1, bytes_read, destination);
        if (bytes_written != bytes_read) {
            perror("Write error during backup!");
            fclose(source);
            fclose(destination);
            return -1;
        }
    }

    // Cleanup time! 🧹
    fclose(source);
    fclose(destination);

    return 0;
}

int main(int argc, char *argv[]) {
    // Check if the user gave us enough info!
    if (argc < 3) {
        printf("Usage: %s <source file> <backup file>\n", argv[0]);
        return -1;
    }

    // Let's do this backup thing! 🤘
    if (backup_file(argv[1], argv[2]) == 0) {
        printf("Backup successful! Your data is safe and sound! 🛡️✨\n");
    } else {
        printf("Backup failed! Oh no, something went wrong! 😭\n");
    }

    return 0;
}