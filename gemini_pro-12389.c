//GEMINI-pro DATASET v1.0 Category: File handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom error code
#define MY_ERROR -1

// Define a custom file structure
typedef struct {
    FILE *file;
    char *name;
    size_t size;
} MyFile;

// Create a new file
MyFile *my_fopen(const char *name, const char *mode) {
    // Allocate memory for the file structure
    MyFile *file = malloc(sizeof(MyFile));
    if (file == NULL) {
        return NULL;
    }

    // Open the file
    file->file = fopen(name, mode);
    if (file->file == NULL) {
        free(file);
        return NULL;
    }

    // Get the file size
    fseek(file->file, 0, SEEK_END);
    file->size = ftell(file->file);
    fseek(file->file, 0, SEEK_SET);

    // Copy the file name
    file->name = malloc(strlen(name) + 1);
    if (file->name == NULL) {
        fclose(file->file);
        free(file);
        return NULL;
    }
    strcpy(file->name, name);

    // Return the file structure
    return file;
}

// Close a file
void my_fclose(MyFile *file) {
    // Close the file
    fclose(file->file);

    // Free the file name
    free(file->name);

    // Free the file structure
    free(file);
}

// Read data from a file
size_t my_fread(void *ptr, size_t size, size_t nmemb, MyFile *file) {
    // Read the data from the file
    size_t nread = fread(ptr, size, nmemb, file->file);

    // Check for errors
    if (ferror(file->file)) {
        return MY_ERROR;
    }

    // Return the number of bytes read
    return nread;
}

// Write data to a file
size_t my_fwrite(const void *ptr, size_t size, size_t nmemb, MyFile *file) {
    // Write the data to the file
    size_t nwritten = fwrite(ptr, size, nmemb, file->file);

    // Check for errors
    if (ferror(file->file)) {
        return MY_ERROR;
    }

    // Return the number of bytes written
    return nwritten;
}

// Seek to a position in a file
int my_fseek(MyFile *file, long int offset, int whence) {
    // Seek to the position in the file
    int result = fseek(file->file, offset, whence);

    // Check for errors
    if (result != 0) {
        return MY_ERROR;
    }

    // Return the result
    return result;
}

// Get the current position in a file
long int my_ftell(MyFile *file) {
    // Get the current position in the file
    long int position = ftell(file->file);

    // Check for errors
    if (position == -1) {
        return MY_ERROR;
    }

    // Return the position
    return position;
}

// Get the size of a file
size_t my_fsize(MyFile *file) {
    // Return the size of the file
    return file->size;
}

// Get the name of a file
const char *my_fname(MyFile *file) {
    // Return the name of the file
    return file->name;
}

// Main function
int main() {
    // Create a file
    MyFile *file = my_fopen("test.txt", "w");
    if (file == NULL) {
        perror("my_fopen");
        return EXIT_FAILURE;
    }

    // Write data to the file
    const char *data = "This is a test.\n";
    size_t nwritten = my_fwrite(data, strlen(data), 1, file);
    if (nwritten != 1) {
        perror("my_fwrite");
        my_fclose(file);
        return EXIT_FAILURE;
    }

    // Seek to the beginning of the file
    int result = my_fseek(file, 0, SEEK_SET);
    if (result != 0) {
        perror("my_fseek");
        my_fclose(file);
        return EXIT_FAILURE;
    }

    // Read data from the file
    char buffer[1024];
    size_t nread = my_fread(buffer, sizeof(buffer), 1, file);
    if (nread != 1) {
        perror("my_fread");
        my_fclose(file);
        return EXIT_FAILURE;
    }

    // Print the data to the console
    printf("%s", buffer);

    // Close the file
    my_fclose(file);

    return EXIT_SUCCESS;
}