//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Function prototype declarations
void create_file(const char *filename);
void write_to_file(const char *filename);
void read_from_file(const char *filename);
void manipulate_file(const char *filename);
void delete_file(const char *filename);
void copy_file_content(const char *source, const char *destination);

int main() {
    char *filename = "mysterious_file.txt";
    char *copy_filename = "copy_of_mysterious_file.txt";

    printf("Welcome to the enigmatic file handler program!\n");

    // Step 1: Create a file
    create_file(filename);
    
    // Step 2: Write data to the file
    write_to_file(filename);
    
    // Step 3: Read and display the content of the file
    read_from_file(filename);
    
    // Step 4: Manipulate contents of the file
    manipulate_file(filename);
    
    // Step 5: Copy the contents to another file
    copy_file_content(filename, copy_filename);
    
    // Step 6: Read the copy to verify
    printf("\nContents of the copied file (%s):\n", copy_filename);
    read_from_file(copy_filename);
    
    // Step 7: Clean up - delete the original and copied files
    delete_file(filename);
    delete_file(copy_filename);

    printf("\nAll operations completed successfully. The shadows of the files dissipate.\n");
    return 0;
}

// Function to create a file
void create_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to create file");
        exit(EXIT_FAILURE);
    }
    fclose(file);
    printf("File created: %s\n", filename);
}

// Function to write to the file
void write_to_file(const char *filename) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Unable to open file for writing");
        exit(EXIT_FAILURE);
    }
    
    // Mysterious text to write
    fprintf(file, "In a realm where shadows linger,\n");
    fprintf(file, "A tale is spun from whispered words,\n");
    fprintf(file, "Woven with the threads of time,\n");
    fprintf(file, "Caught in the dance of reality and dreams.\n");
    
    fclose(file);
    printf("Data written to file: %s\n", filename);
}

// Function to read from the file
void read_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file for reading");
        exit(EXIT_FAILURE);
    }
    
    char buffer[256];
    printf("Contents of %s:\n", filename);
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    fclose(file);
}

// Function to manipulate (append) the file
void manipulate_file(const char *filename) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Unable to open file for appending");
        exit(EXIT_FAILURE);
    }

    // More mysterious musings
    fprintf(file, "As the moonlight flickers,\n");
    fprintf(file, "New horizons beckon silently,\n");
    fprintf(file, "In the cauldron of thoughts,\n");
    fprintf(file, "Echoes of the past stir the now.\n");
    
    fclose(file);
    printf("Manipulated the file: %s\n", filename);
}

// Function to delete a file
void delete_file(const char *filename) {
    if (remove(filename) == 0) {
        printf("Successfully deleted file: %s\n", filename);
    } else {
        perror("Error deleting file");
    }
}

// Function to copy file content from source to destination
void copy_file_content(const char *source, const char *destination) {
    FILE *src = fopen(source, "r");
    if (src == NULL) {
        perror("Unable to open source file for copying");
        exit(EXIT_FAILURE);
    }

    FILE *dest = fopen(destination, "w");
    if (dest == NULL) {
        fclose(src);
        perror("Unable to open destination file for copying");
        exit(EXIT_FAILURE);
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), src) != NULL) {
        fputs(buffer, dest);
    }

    fclose(src);
    fclose(dest);
    printf("Copied contents from %s to %s\n", source, destination);
}