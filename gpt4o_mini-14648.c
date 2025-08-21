//GPT-4o-mini DATASET v1.0 Category: File Synchronizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_FILENAME_LENGTH 100
#define MAX_BUFFER_SIZE 1024

void display_intro() {
    printf("Welcome to File Frolic - The Wacky File Synchronizer!\n");
    printf("Let's make sure your files are dancing in perfect harmony.\n\n");
}

void prompt_file_names(char *source, char *destination) {
    printf("Please enter the name of the source file: ");
    fgets(source, MAX_FILENAME_LENGTH, stdin);
    source[strcspn(source, "\n")] = 0; // Remove newline character

    printf("Now, enter the name of the destination file: ");
    fgets(destination, MAX_FILENAME_LENGTH, stdin);
    destination[strcspn(destination, "\n")] = 0; // Remove newline character
}

void sync_files(const char *source, const char *destination) {
    FILE *src_file, *dest_file;
    char buffer[MAX_BUFFER_SIZE];
    size_t bytes_read;

    // Open source file for reading
    src_file = fopen(source, "r");
    if (src_file == NULL) {
        perror("Oops! Could not open source file. Did you bribe the file gremlins?");
        exit(EXIT_FAILURE);
    }

    // Open destination file for writing (create or truncate)
    dest_file = fopen(destination, "w");
    if (dest_file == NULL) {
        perror("Oh no! Can't open destination file. The files are not in sync yet.");
        fclose(src_file);
        exit(EXIT_FAILURE);
    }

    // Let's copy the data and make sure no bytes are left behind!
    printf("Synchronizing files... \n");
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src_file)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_file);
    }

    printf("Synchronization complete! Your files are now best friends.\n");

    // Close the files
    fclose(src_file);
    fclose(dest_file);
}

void display_goodbye() {
    printf("\nThanks for using File Frolic! Remember, sharing is caring, especially with files.\n");
    printf("Don't forget to give your files a treat for being such good buddies!\n");
}

int main() {
    char source[MAX_FILENAME_LENGTH], destination[MAX_FILENAME_LENGTH];

    display_intro();
    
    prompt_file_names(source, destination);
    
    sync_files(source, destination);
    
    display_goodbye();

    return 0;
}