//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PATH_LENGTH 256
#define CMD_SIZE 512
#define SHELL "sh"

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void create_file(const char *filepath) {
    int fd = open(filepath, O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (fd < 0)
        error_exit("Error creating file");
    close(fd);
}

void write_to_file(const char *filepath, const char *content) {
    int fd = open(filepath, O_WRONLY | O_APPEND);
    if (fd < 0)
        error_exit("Error writing to file");

    if (write(fd, content, strlen(content)) < 0)
        error_exit("Error writing to file");

    close(fd);
}

void read_file(const char *filepath) {
    char buffer[256];
    FILE *file = fopen(filepath, "r");
    if (file == NULL)
        error_exit("Error opening file for reading");

    while (fgets(buffer, sizeof(buffer), file) != NULL)
        printf("%s", buffer);

    fclose(file);
}

void execute_command(const char *command) {
    char cmd[CMD_SIZE];
    snprintf(cmd, sizeof(cmd), "%s -c \"%s\"", SHELL, command);
    system(cmd);
}

void list_files(const char *directory) {
    char command[CMD_SIZE];
    snprintf(command, sizeof(command), "ls -l %s", directory);
    execute_command(command);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *directory = argv[1];
    char filepath[MAX_PATH_LENGTH];

    snprintf(filepath, sizeof(filepath), "%s/my_log.txt", directory);
    create_file(filepath);
    write_to_file(filepath, "Log Created!\n");

    write_to_file(filepath, "Listing Files:\n");
    list_files(directory);

    write_to_file(filepath, "Reading Log:\n");
    read_file(filepath);

    write_to_file(filepath, "Adding More Logs...\n");
    write_to_file(filepath, "Log Entry: Everything works!\n");

    execute_command("echo 'This is a system administration program.'");
    
    return 0;
}