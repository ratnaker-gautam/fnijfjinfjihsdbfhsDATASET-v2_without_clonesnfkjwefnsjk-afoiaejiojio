//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MALICIOUS_KEYWORDS 3

// List of malicious keywords to look for
const char *malicious_keywords[MALICIOUS_KEYWORDS] = {
    "virus",
    "malware",
    "trojan"
};

// Function to scan a single file for malicious keywords
int scan_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file: %s\n", filename);
        return 0; // Could not open file
    }

    char buffer[BUFFER_SIZE];
    int found = 0;

    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        for (int i = 0; i < MALICIOUS_KEYWORDS; i++) {
            if (strstr(buffer, malicious_keywords[i]) != NULL) {
                printf("Malicious keyword '%s' found in file: %s\n", malicious_keywords[i], filename);
                found = 1;
            }
        }
    }

    fclose(file);
    return found;
}

// Function to scan a directory for files
void scan_directory(const char *directory) {
    char command[256];
    
    // Command to list all files in the directory
    snprintf(command, sizeof(command), "find %s -type f > file_list.txt", directory);
    system(command); // Execute the command to generate file list

    FILE *file_list = fopen("file_list.txt", "r");
    if (file_list == NULL) {
        printf("Could not open the file list.\n");
        return;
    }

    char filename[256];
    while (fgets(filename, sizeof(filename), file_list) != NULL) {
        // Remove newline character from filename
        filename[strcspn(filename, "\n")] = 0;
        scan_file(filename); // Scan each file
    }

    fclose(file_list);
    system("rm file_list.txt"); // Cleanup the temporary file list
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    printf("Scanning directory: %s\n", argv[1]);
    scan_directory(argv[1]);

    printf("Scan complete.\n");
    return 0;
}