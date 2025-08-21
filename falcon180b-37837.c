//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage:./program source_file destination_file\n");
        return 1;
    }

    char *source_file = argv[1];
    char *destination_file = argv[2];

    FILE *source_fp = fopen(source_file, "rb");
    if (source_fp == NULL) {
        printf("Error opening source file: %s\n", source_file);
        return 1;
    }

    FILE *destination_fp = fopen(destination_file, "wb");
    if (destination_fp == NULL) {
        printf("Error opening destination file: %s\n", destination_file);
        fclose(source_fp);
        return 1;
    }

    struct stat source_stat, destination_stat;
    stat(source_file, &source_stat);
    stat(destination_file, &destination_stat);

    if (source_stat.st_size!= destination_stat.st_size) {
        printf("Files are not synchronized.\n");
        fclose(source_fp);
        fclose(destination_fp);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    while (1) {
        int bytes_read = fread(buffer, 1, BUFFER_SIZE, source_fp);
        if (bytes_read == 0) {
            break;
        }

        int bytes_written = fwrite(buffer, 1, bytes_read, destination_fp);
        if (bytes_written!= bytes_read) {
            printf("Error writing to destination file: %s\n", destination_file);
            fclose(source_fp);
            fclose(destination_fp);
            return 1;
        }
    }

    printf("Files are synchronized.\n");
    fclose(source_fp);
    fclose(destination_fp);
    return 0;
}