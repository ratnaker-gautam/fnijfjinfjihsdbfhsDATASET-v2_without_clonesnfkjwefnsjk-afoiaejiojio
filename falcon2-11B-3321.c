//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to get the size of a file
int get_file_size(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return -1;
    }

    fseek(file, 0, SEEK_END);
    int size = ftell(file);
    fclose(file);
    return size;
}

// Function to backup a file
void backup_file(const char* source_filename, const char* dest_filename) {
    int source_size = get_file_size(source_filename);
    if (source_size < 0) {
        fprintf(stderr, "Error: Could not get size of file %s\n", source_filename);
        return;
    }

    FILE* source_file = fopen(source_filename, "rb");
    if (source_file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", source_filename);
        return;
    }

    FILE* dest_file = fopen(dest_filename, "wb");
    if (dest_file == NULL) {
        fprintf(stderr, "Error: Could not create file %s\n", dest_filename);
        fclose(source_file);
        return;
    }

    char buffer[1024];
    int bytes_read;
    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), source_file)) > 0) {
        fwrite(buffer, sizeof(char), bytes_read, dest_file);
    }

    fclose(source_file);
    fclose(dest_file);
}

int main() {
    const char* source_filename = "input.txt";
    const char* dest_filename = "backup.txt";

    backup_file(source_filename, dest_filename);

    return 0;
}