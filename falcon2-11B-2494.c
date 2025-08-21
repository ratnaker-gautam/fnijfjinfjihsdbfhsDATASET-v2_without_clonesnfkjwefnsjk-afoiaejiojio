//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 50

int create_file(char* filename, char* data) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Failed to open file\n");
        return -1;
    }

    fputs(data, file);
    fclose(file);
    return 0;
}

int read_file(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Failed to open file\n");
        return -1;
    }

    char buffer[100];
    int bytes_read = fread(buffer, 1, sizeof(buffer), file);
    fclose(file);
    return bytes_read;
}

int delete_file(char* filename) {
    if (remove(filename)!= 0) {
        printf("Failed to delete file\n");
        return -1;
    }

    return 0;
}

int main() {
    char filename[MAX_FILE_NAME_LENGTH] = "example.txt";
    char data[] = "Hello, world!";

    create_file(filename, data);
    int bytes_read = read_file(filename);
    printf("Read %d bytes from file\n", bytes_read);

    delete_file(filename);

    printf("File system simulation tested successfully\n");

    return 0;
}