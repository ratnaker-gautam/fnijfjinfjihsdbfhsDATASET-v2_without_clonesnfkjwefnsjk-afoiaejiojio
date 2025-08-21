//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILENAME_LEN 256
#define BLOCK_SIZE 512
#define RECOVERY_FILE_PREFIX "recovered_"
#define MAX_RECOVERY_FILES 100
#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB for demo purposes

void display_header() {
    printf("=========================================\n");
    printf("       PARANOID DATA RECOVERY TOOL      \n");
    printf("=========================================\n");
}

void log_message(const char *message) {
    FILE *log_file = fopen("recovery_tool.log", "a");
    if (log_file) {
        fprintf(log_file, "%s\n", message);
        fclose(log_file);
    }
}

void recover_data(const char *filename, const char *dest_filename) {
    int source_fd = open(filename, O_RDONLY);
    if (source_fd < 0) {
        log_message("Error: Unable to open the source file for reading.");
        return;
    }

    int dest_fd = open(dest_filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        log_message("Error: Unable to create the destination file.");
        close(source_fd);
        return;
    }

    char buffer[BLOCK_SIZE];
    ssize_t bytes_read, bytes_written;
    while ((bytes_read = read(source_fd, buffer, BLOCK_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written < 0) {
            log_message("Error: Failed to write data to the recovery file.");
            break;
        }
    }

    if (bytes_read < 0) {
        log_message("Error: Failed to read from the source file.");
    }

    close(source_fd);
    close(dest_fd);
    
    if (bytes_written >= 0) {
        log_message("Successfully recovered data.");
    }
}

void paranoid_recover(const char *filename) {
    char dest_filename[MAX_FILENAME_LEN];
    snprintf(dest_filename, sizeof(dest_filename), "%s%s", RECOVERY_FILE_PREFIX, filename);

    struct stat file_stat;
    if (stat(filename, &file_stat) == -1) {
        log_message("Error: Cannot retrieve file statistics.");
        return;
    }
    
    if (file_stat.st_size > MAX_FILE_SIZE) {
        log_message("Error: File exceeds maximum recovery size limit.");
        return;
    }

    recover_data(filename, dest_filename);
}

int main(int argc, char *argv[]) {
    display_header();
    
    if (argc < 2) {
        printf("Usage: %s <file_to_recover_1> <file_to_recover_2> ... <file_to_recover_n>\n", argv[0]);
        log_message("Error: No files provided for recovery.");
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        log_message("Initiating recovery process...");
        paranoid_recover(argv[i]);
    }

    printf("Recovery process completed. Check recovery_tool.log for details.\n");
    return EXIT_SUCCESS;
}