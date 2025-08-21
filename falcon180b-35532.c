//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 10000000 // Maximum file size in bytes

// Function prototypes
int read_file(FILE *fp, char *buffer);
int write_file(FILE *fp, char *buffer);
int recover_data(char *filename);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    recover_data(argv[1]);
    return 0;
}

int read_file(FILE *fp, char *buffer) {
    int bytes_read = 0;
    while ((bytes_read < MAX_FILE_SIZE) && (fgets(buffer, MAX_FILE_SIZE - bytes_read, fp)!= NULL)) {
        bytes_read += strlen(buffer);
    }
    buffer[bytes_read] = '\0';
    return bytes_read;
}

int write_file(FILE *fp, char *buffer) {
    return fputs(buffer, fp);
}

int recover_data(char *filename) {
    FILE *fp;
    char buffer[MAX_FILE_SIZE];
    int bytes_read, bytes_written;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file for reading: %s\n", filename);
        exit(1);
    }

    bytes_read = read_file(fp, buffer);
    fclose(fp);

    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file for writing: %s\n", filename);
        exit(1);
    }

    bytes_written = write_file(fp, buffer);
    fclose(fp);

    printf("Recovered %d bytes of data from %s\n", bytes_written, filename);
    return 0;
}