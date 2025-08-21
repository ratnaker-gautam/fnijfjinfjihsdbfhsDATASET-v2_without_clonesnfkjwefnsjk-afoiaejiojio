//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: multivariable
#include <stdio.h>

// Function to open a file and read its contents
FILE *open_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return NULL;
    }
    return file;
}

// Function to write data to a file
int write_to_file(const char *filename, const char *data) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }
    fwrite(data, 1, strlen(data), file);
    fclose(file);
    return 0;
}

// Function to close a file
int close_file(FILE *file) {
    if (!file) {
        return 1;
    }
    fclose(file);
    return 0;
}

int main() {
    char filename[100];
    printf("Enter a filename: ");
    fgets(filename, sizeof(filename), stdin);
    
    FILE *file = open_file(filename);
    if (!file) {
        return 1;
    }
    
    char data[100];
    printf("Enter some data: ");
    fgets(data, sizeof(data), stdin);
    
    write_to_file(filename, data);
    
    close_file(file);
    
    return 0;
}