//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int is_virus(const char* file_path) {
    // Open the file for reading
    int fd = open(file_path, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    // Read the entire file into a buffer
    char buffer[1000000];
    int bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }
    
    // Close the file
    close(fd);
    
    // Scan the buffer for virus signatures
    for (int i = 0; i < bytes_read; i++) {
        if (memcmp(buffer + i, "VIRUS", 5) == 0) {
            printf("Virus found at offset %d\n", i);
            exit(EXIT_SUCCESS);
        }
    }
    
    // No virus found
    printf("No virus found\n");
    exit(EXIT_SUCCESS);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    is_virus(argv[1]);
    
    return 0;
}