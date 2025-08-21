//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define MAGIC_NUMBER "DATREC"
#define FILENAME "recovered_data.dat"

typedef struct {
    char magic[8];
    unsigned long offset;
    unsigned long size;
} data_header;

void recover_data(const char *source_file, const char *backup_file){
    int source_fd, backup_fd;
    
    // Open source file
    if ((source_fd = open(source_file, O_RDONLY)) < 0) {
        perror("Error opening source file");
        exit(EXIT_FAILURE);
    }

    // Open/create backup file
    if ((backup_fd = open(backup_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR)) < 0) {
        perror("Error opening backup file");
        close(source_fd);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_written;
    
    // Read from source file and write to backup file
    while ((bytes_read = read(source_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(backup_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to backup file");
            close(source_fd);
            close(backup_fd);
            exit(EXIT_FAILURE);
        }
    }

    // Error checking on read
    if (bytes_read < 0) {
        perror("Error reading source file");
    }

    close(source_fd);
    close(backup_fd);
    printf("Data successfully recovered to %s\n", backup_file);
}

void create_data_file(const char *filename){
    int fd;
    if ((fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR)) < 0) {
        perror("Error creating data file");
        exit(EXIT_FAILURE);
    }

    // Create a mock data file with some data
    const char *data = "This is some mock data for recovery.\n";
    write(fd, data, strlen(data));

    // Simulating a header for recovery
    data_header header;
    strcpy(header.magic, MAGIC_NUMBER);
    header.offset = 0; // starting position
    header.size = strlen(data);

    // Write header to the file
    write(fd, &header, sizeof(data_header));
    
    close(fd);
    printf("Mock data file '%s' created successfully!\n", filename);
}

void print_recovery_info(const char *filename){
    int fd;
    if((fd = open(filename, O_RDONLY)) < 0) {
        perror("Error opening recovery file");
        exit(EXIT_FAILURE);
    }

    data_header header;
    // Read the header back
    read(fd, &header, sizeof(data_header));

    if (strcmp(header.magic, MAGIC_NUMBER) == 0) {
        printf("Recovery Info:\n");
        printf("Magic Number: %s\n", header.magic);
        printf("Data Offset: %lu\n", header.offset);
        printf("Data Size: %lu bytes\n", header.size);
    } else {
        printf("Invalid magic number in the recovery file.\n");
    }

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_file> <backup_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *source_file = argv[1];
    const char *backup_file = argv[2];

    create_data_file(source_file);
    recover_data(source_file, backup_file);
    print_recovery_info(backup_file);

    return 0;
}