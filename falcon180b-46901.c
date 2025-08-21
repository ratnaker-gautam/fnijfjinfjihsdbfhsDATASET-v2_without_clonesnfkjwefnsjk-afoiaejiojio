//Falcon-180B DATASET v1.0 Category: System administration ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_SIZE 1024

void print_help(void) {
    printf("Usage:./program <file_path> <operation> [arguments]\n");
    printf("Operations:\n");
    printf("  read\n");
    printf("  write\n");
    printf("  append\n");
    printf("  delete\n");
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        print_help();
    }

    char *file_path = argv[1];
    char *operation = argv[2];

    if (strcmp(operation, "read") == 0) {
        read_file(file_path);
    } else if (strcmp(operation, "write") == 0) {
        if (argc < 4) {
            print_help();
        }
        char *data = argv[3];
        write_file(file_path, data);
    } else if (strcmp(operation, "append") == 0) {
        if (argc < 4) {
            print_help();
        }
        char *data = argv[3];
        append_file(file_path, data);
    } else if (strcmp(operation, "delete") == 0) {
        delete_file(file_path);
    } else {
        print_help();
    }

    return 0;
}

void read_file(char *file_path) {
    int fd = open(file_path, O_RDONLY);
    if (fd == -1) {
        printf("Error: Failed to open file '%s'\n", file_path);
        exit(1);
    }

    char buffer[MAX_LINE_SIZE];
    while (read(fd, buffer, MAX_LINE_SIZE) > 0) {
        printf("%s", buffer);
    }

    close(fd);
}

void write_file(char *file_path, char *data) {
    int fd = open(file_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        printf("Error: Failed to open file '%s'\n", file_path);
        exit(1);
    }

    write(fd, data, strlen(data));
    close(fd);
}

void append_file(char *file_path, char *data) {
    int fd = open(file_path, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) {
        printf("Error: Failed to open file '%s'\n", file_path);
        exit(1);
    }

    write(fd, data, strlen(data));
    close(fd);
}

void delete_file(char *file_path) {
    if (remove(file_path) == -1) {
        printf("Error: Failed to delete file '%s'\n", file_path);
        exit(1);
    }
}