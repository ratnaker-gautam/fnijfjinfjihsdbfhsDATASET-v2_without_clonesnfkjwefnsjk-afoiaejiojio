//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 256
#define MAX_FILE_LENGTH 1024

// Structure to store file information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char contents[MAX_FILE_LENGTH];
} file_info;

// Function to read a file and store its contents in a struct
file_info read_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Store file contents in a buffer
    char buffer[MAX_FILE_LENGTH];
    fread(buffer, 1, MAX_FILE_LENGTH, file);

    // Close the file and return the contents
    fclose(file);

    file_info info;
    strcpy(info.name, filename);
    strcpy(info.contents, buffer);

    return info;
}

// Function to write a file with a given name and contents
void write_file(const char* filename, const char* contents) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the contents to the file
    fwrite(contents, 1, strlen(contents), file);

    // Close the file
    fclose(file);
}

int main() {
    // Create a list of files to read and write
    char* files[] = {"example1.txt", "example2.txt", "example3.txt"};
    file_info files_info[3];

    // Read each file and store its contents in a struct
    for (int i = 0; i < 3; i++) {
        files_info[i] = read_file(files[i]);
    }

    // Write a new file with a random name and contents
    char new_name[256];
    generate_random_name(new_name);
    char new_contents[1024];
    generate_random_contents(new_contents);
    write_file(new_name, new_contents);

    // Print the contents of each file
    for (int i = 0; i < 3; i++) {
        printf("%s: %s\n", files[i], files_info[i].contents);
    }

    return 0;
}

// Function to generate a random name for a file
void generate_random_name(char* name) {
    srand(time(NULL));
    int len = strlen(name);
    for (int i = 0; i < len; i++) {
        name[i] = 'A' + (rand() % 26);
    }
}

// Function to generate a random contents for a file
void generate_random_contents(char* contents) {
    srand(time(NULL));
    int len = strlen(contents);
    for (int i = 0; i < len; i++) {
        contents[i] = 'A' + (rand() % 26);
    }
}