//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>

// CUSTOMIZABLE SETTINGS
#define MAX_FILE_SIZE (1024 * 1024) // Maximum file size to scan (1MB)
#define SIGNATURE_COUNT 10 // Number of virus signatures
#define SIGNATURE_MAX_SIZE 256 // Maximum length of a virus signature

// VIRUS SIGNATURES
char *signatures[SIGNATURE_COUNT] = {
    "EICAR-STANDARD-ANTIVIRUS-TEST-FILE",
    "MZ", // DOS executable
    "ELF", // ELF executable
    "PE", // PE executable
    "RAT", // Remote Access Trojan
    "KEYLOGGER",
    "VIRUS",
    "MALWARE",
    "SPYWARE",
    "WORMS"
};

// FUNCTION DECLARATIONS
int is_valid_file(const char *filename);
int scan_file(const char *filename);
void print_scan_results(int scan_count, int infected_count);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file1> [file2] ...\n", argv[0]);
        return EXIT_FAILURE;
    }

    int scan_count = 0; // Number of files scanned
    int infected_count = 0; // Number of infected files

    // Iterate over each file argument
    for (int i = 1; i < argc; i++) {
        const char *filename = argv[i];

        // Check if the file exists and is valid
        if (!is_valid_file(filename)) {
            printf("Error: Invalid file '%s'\n", filename);
            continue;
        }

        // Scan the file for viruses
        int scan_result = scan_file(filename);
        scan_count++;

        // Update infected file count if infected
        if (scan_result > 0) {
            infected_count++;
        }
    }

    // Print the scan results
    print_scan_results(scan_count, infected_count);

    return EXIT_SUCCESS;
}

int is_valid_file(const char *filename) {
    struct stat file_info;

    // Check if the file exists
    if (stat(filename, &file_info) != 0) {
        return 0;
    }

    // Check if the file is a regular file
    if (!S_ISREG(file_info.st_mode)) {
        return 0;
    }

    // Check if the file is within the maximum size limit
    if (file_info.st_size > MAX_FILE_SIZE) {
        return 0;
    }

    return 1;
}

int scan_file(const char *filename) {
    int fd; // File descriptor
    unsigned char buffer[MAX_FILE_SIZE]; // File buffer
    ssize_t bytes_read; // Number of bytes read

    // Open the file for reading
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return -1;
    }

    // Read the file into the buffer
    bytes_read = read(fd, buffer, MAX_FILE_SIZE);
    if (bytes_read == -1) {
        perror("Error reading file");
        close(fd);
        return -1;
    }

    // Close the file
    close(fd);

    int infected = 0; // Infected flag

    // Iterate over each virus signature
    for (int i = 0; i < SIGNATURE_COUNT; i++) {
        size_t signature_len = strlen(signatures[i]);

        // Search for the virus signature in the file buffer
        if (memmem(buffer, bytes_read, signatures[i], signature_len)) {
            printf("Virus signature '%s' found in file '%s'\n", signatures[i], filename);
            infected = 1;
            break;
        }
    }

    return infected;
}

void print_scan_results(int scan_count, int infected_count) {
    printf("Scanned %d files\n", scan_count);

    if (infected_count > 0) {
        printf("%d files infected\n", infected_count);
    } else {
        printf("No viruses found\n");
    }
}