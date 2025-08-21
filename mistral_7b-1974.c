//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define DIARY_FILE "/.digidairy"
#define ENTRY_SIZE 256

int main(int argc, char *argv[]) {
    int fd;
    char *entry, *ptr;
    struct stat file_stat;

    if (argc > 1) {
        printf("Usage: digidairy [write|read] [message]\n");
        return 1;
    }

    fd = open(DIARY_FILE, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd < 0) {
        perror("Error opening diary file");
        return 1;
    }

    if (fstat(fd, &file_stat) < 0) {
        perror("Error getting file size");
        close(fd);
        return 1;
    }

    entry = malloc(ENTRY_SIZE);

    if (entry == NULL) {
        perror("Error allocating memory for entry");
        close(fd);
        return 1;
    }

    if (lseek(fd, file_stat.st_size, SEEK_SET) < 0) {
        perror("Error moving file pointer to end of file");
        free(entry);
        close(fd);
        return 1;
    }

    if (argc == 2 && strcmp(argv[1], "write") == 0) {
        fgets(entry, ENTRY_SIZE, stdin);
        ptr = strrchr(entry, '\n');
        if (ptr != NULL) *ptr = '\0';
        write(fd, entry, strlen(entry) + 1);
        printf("Entry saved successfully.\n");
    }

    if (argc == 2 && strcmp(argv[1], "read") == 0) {
        lseek(fd, -(file_stat.st_size - ENTRY_SIZE), SEEK_SET);
        read(fd, entry, ENTRY_SIZE);
        printf("%s\n", entry);
    }

    free(entry);
    close(fd);
    return 0;
}