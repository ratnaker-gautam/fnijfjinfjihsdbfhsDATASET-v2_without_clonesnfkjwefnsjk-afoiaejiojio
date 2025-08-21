//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LOG_FILE_SIZE 100000
#define MAX_LOG_MESSAGE_LEN 256

// Structure to hold log file information
typedef struct {
    char *filename;
    size_t filesize;
    size_t messagesize;
} log_file_info_t;

// Function to read log files and calculate statistics
void calculate_statistics(const char *log_dir) {
    DIR *dirp;
    struct dirent *dent;
    log_file_info_t files[10];
    int i;

    // Open the log directory and read its contents
    if ((dirp = opendir(log_dir)) == NULL) {
        perror("Failed to open log directory");
        return;
    }

    // Initialize the log file information array
    for (i = 0; i < 10; i++) {
        files[i].filename = NULL;
        files[i].filesize = 0;
        files[i].messagesize = 0;
    }

    // Read each log file in the directory
    while ((dent = readdir(dirp)) != NULL) {
        // Skip over non-log files
        if (dent->d_name[0] != '.' && strcmp(dent->d_name, "log") != 0) {
            continue;
        }

        // Get the log file name and size
        char *filename = dent->d_name;
        struct stat stat_buf;
        if (stat(filename, &stat_buf) < 0) {
            perror("Failed to stat log file");
            continue;
        }

        // Calculate the file size and message size
        files[i].filename = filename;
        files[i].filesize = stat_buf.st_size;
        files[i].messagesize = 0;

        // Open the log file and read its contents
        FILE *file = fopen(filename, "r");
        if (file == NULL) {
            perror("Failed to open log file");
            continue;
        }

        // Calculate the number of messages and their size
        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            // Ignore empty lines and comments
            if (strlen(buffer) == 0 || buffer[0] == '#') {
                continue;
            }

            // Calculate the message size
            size_t messagesize = strlen(buffer) + 1;

            // Update the log file information
            files[i].messagesize += messagesize;
        }

        // Close the log file
        fclose(file);
    }

    // Print the log file information and statistics
    for (i = 0; i < 10; i++) {
        printf("Log file %s: %zu bytes, %zu messages\n", files[i].filename, files[i].filesize, files[i].messagesize);
    }

    // Close the log directory
    closedir(dirp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_dir>\n", argv[0]);
        return 1;
    }

    // Set the log directory
    char *log_dir = argv[1];

    // Calculate the statistics
    calculate_statistics(log_dir);

    return 0;
}