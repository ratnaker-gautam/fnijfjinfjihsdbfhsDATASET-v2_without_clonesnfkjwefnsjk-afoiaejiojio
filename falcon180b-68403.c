//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_FILE_SIZE (1024*1024*10) // 10 MB
#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"

int is_virus(char *file_content, int file_size) {
    int i;
    for (i = 0; i < file_size; i++) {
        if (file_content[i] == VIRUS_SIGNATURE[i % strlen(VIRUS_SIGNATURE)]) {
            return 1;
        }
    }
    return 0;
}

void scan_file(char *file_path) {
    int file_size;
    char *file_content = NULL;
    int fd;

    fd = open(file_path, O_RDONLY);
    if (fd == -1) {
        printf("Error opening file %s\n", file_path);
        return;
    }

    file_size = lseek(fd, 0, SEEK_END);
    if (file_size <= 0) {
        printf("Error getting file size for %s\n", file_path);
        close(fd);
        return;
    }

    if (file_size > MAX_FILE_SIZE) {
        printf("File %s is too large to scan\n", file_path);
        close(fd);
        return;
    }

    file_content = malloc(file_size + 1);
    if (file_content == NULL) {
        printf("Memory allocation error\n");
        close(fd);
        return;
    }

    lseek(fd, 0, SEEK_SET);
    file_size = read(fd, file_content, file_size);
    if (file_size!= file_size) {
        printf("Error reading file %s\n", file_path);
        free(file_content);
        close(fd);
        return;
    }

    close(fd);

    if (is_virus(file_content, file_size)) {
        printf("Virus found in file %s\n", file_path);
    } else {
        printf("File %s is clean\n", file_path);
    }

    free(file_content);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);
    return 0;
}