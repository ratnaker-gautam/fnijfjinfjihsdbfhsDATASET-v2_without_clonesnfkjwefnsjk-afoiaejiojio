//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: backup_file source_file destination_file\n");
        return 1;
    }

    char* source_file = argv[1];
    char* destination_file = argv[2];

    struct stat source_stat;
    if (stat(source_file, &source_stat) == -1) {
        perror("stat");
        return 1;
    }

    if (stat(destination_file, &source_stat) == -1) {
        printf("Destination file already exists.\n");
        return 1;
    }

    FILE* source_file_ptr = fopen(source_file, "r");
    if (source_file_ptr == NULL) {
        perror("fopen");
        return 1;
    }

    FILE* destination_file_ptr = fopen(destination_file, "w");
    if (destination_file_ptr == NULL) {
        perror("fopen");
        fclose(source_file_ptr);
        return 1;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), source_file_ptr)!= NULL) {
        fputs(buffer, destination_file_ptr);
    }

    fclose(source_file_ptr);
    fclose(destination_file_ptr);

    printf("Backup completed.\n");
    return 0;
}