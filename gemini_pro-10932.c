//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    char *name;
    size_t size;
    char *data;
} file_t;

typedef struct {
    char *path;
    size_t num_files;
    file_t *files;
} directory_t;

typedef struct {
    char *name;
    size_t num_directories;
    directory_t *directories;
} partition_t;

typedef struct {
    char *name;
    size_t num_partitions;
    partition_t *partitions;
} disk_t;

void print_disk(disk_t *disk) {
    printf("Disk: %s\n", disk->name);
    for (size_t i = 0; i < disk->num_partitions; i++) {
        print_partition(&disk->partitions[i]);
    }
}

void print_partition(partition_t *partition) {
    printf("Partition: %s\n", partition->name);
    for (size_t i = 0; i < partition->num_directories; i++) {
        print_directory(&partition->directories[i]);
    }
}

void print_directory(directory_t *directory) {
    printf("Directory: %s\n", directory->path);
    for (size_t i = 0; i < directory->num_files; i++) {
        print_file(&directory->files[i]);
    }
}

void print_file(file_t *file) {
    printf("File: %s (%ld bytes)\n", file->name, file->size);
}

int main() {
    // Create a new disk.
    disk_t disk;
    disk.name = "My Disk";
    disk.num_partitions = 2;
    disk.partitions = malloc(sizeof(partition_t) * 2);

    // Create a new partition.
    partition_t partition;
    partition.name = "My Partition";
    partition.num_directories = 2;
    partition.directories = malloc(sizeof(directory_t) * 2);

    // Create a new directory.
    directory_t directory;
    directory.path = "/My Directory";
    directory.num_files = 2;
    directory.files = malloc(sizeof(file_t) * 2);

    // Create a new file.
    file_t file;
    file.name = "My File";
    file.size = 1024;
    file.data = malloc(1024);

    // Add the file to the directory.
    directory.files[0] = file;

    // Add the directory to the partition.
    partition.directories[0] = directory;

    // Add the partition to the disk.
    disk.partitions[0] = partition;

    // Print the disk.
    print_disk(&disk);

    // Free the memory allocated for the disk.
    free(disk.name);
    free(disk.partitions);
    free(partition.name);
    free(partition.directories);
    free(directory.path);
    free(directory.files);
    free(file.name);
    free(file.data);

    return 0;
}