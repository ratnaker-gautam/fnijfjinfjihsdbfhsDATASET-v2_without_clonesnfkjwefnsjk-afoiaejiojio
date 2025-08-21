//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef struct {
    char filename[100];
    int start_sector;
    int num_sectors;
} FileEntry;

void read_directory(int fd, FileEntry* entries, int num_entries) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    lseek(fd, 0, SEEK_SET);

    for (int i = 0; i < num_entries; i++) {
        bytes_read = read(fd, buffer, BUFFER_SIZE);

        if (bytes_read <= 0) {
            printf("Error reading directory.\n");
            exit(1);
        }

        char* name = strtok(buffer, ",");
        strcpy(entries[i].filename, name);

        name = strtok(NULL, ",");
        entries[i].start_sector = atoi(name);

        name = strtok(NULL, ",");
        entries[i].num_sectors = atoi(name);
    }
}

void recover_file(int fd, char* filename, int start_sector, int num_sectors) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    lseek(fd, start_sector * 512, SEEK_SET);

    FILE* output_file = fopen(filename, "wb");

    if (output_file == NULL) {
        printf("Error creating output file.\n");
        exit(1);
    }

    for (int i = 0; i < num_sectors; i++) {
        bytes_read = read(fd, buffer, 512);

        if (bytes_read <= 0) {
            printf("Error reading sector.\n");
            exit(1);
        }

        fwrite(buffer, 1, 512, output_file);
    }

    fclose(output_file);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);

    if (fd == -1) {
        printf("Error opening image file.\n");
        exit(1);
    }

    FileEntry entries[100];
    int num_entries = 0;

    read_directory(fd, entries, 100);

    char filename[100];
    int choice;

    while (1) {
        printf("Select a file to recover:\n");

        for (int i = 0; i < num_entries; i++) {
            printf("%d. %s\n", i+1, entries[i].filename);
        }

        printf("0. Exit\n");

        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > num_entries) {
            printf("Invalid choice.\n");
            continue;
        }

        strcpy(filename, entries[choice-1].filename);
        recover_file(fd, filename, entries[choice-1].start_sector, entries[choice-1].num_sectors);
    }

    close(fd);

    return 0;
}