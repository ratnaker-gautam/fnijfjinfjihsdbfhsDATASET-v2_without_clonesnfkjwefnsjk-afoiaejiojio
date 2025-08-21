//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define COMMAND_SIZE 256
#define BUFFER_SIZE 1024

void print_usage() {
    printf("Usage: metadata_extractor <image_file>\n");
    printf("Extracts and displays metadata from the specified image file using ExifTool.\n");
}

void extract_metadata(const char *image_file) {
    char command[COMMAND_SIZE];
    char buffer[BUFFER_SIZE];
    FILE *fp;

    /* Prepare command to run exiftool */
    snprintf(command, sizeof(command), "exiftool %s", image_file);

    /* Forking a child process to execute the command */
    pid_t pid = fork();
    if(pid < 0) {
        perror("Fork failed");
        return;
    } 
    else if(pid == 0) { // Child process
        // Redirect standard output to a pipe
        FILE *fout = popen(command, "r");
        if (fout == NULL) {
            perror("Failed to run command");
            exit(1);
        }

        // Read output a line at a time - output it.
        while (fgets(buffer, sizeof(buffer), fout) != NULL) {
            printf("%s", buffer);
        }

        pclose(fout);
        exit(0);
    } 
    else { // Parent process
        // Wait for child process to finish
        wait(NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return 1;
    }

    const char *image_file = argv[1];
    extract_metadata(image_file);

    return 0;
}