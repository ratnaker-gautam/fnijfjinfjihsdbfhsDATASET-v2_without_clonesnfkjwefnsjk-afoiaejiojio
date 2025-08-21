//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_PATH 256

int main() {
    char file_path[MAX_PATH];
    int fd;
    char buffer[MAX_PATH];
    char* metadata;
    int metadata_size;
    int ret;

    printf("Enter the file path: ");
    fgets(file_path, MAX_PATH, stdin);

    fd = open(file_path, O_RDONLY);
    if (fd == -1) {
        printf("Error opening file\n");
        return 1;
    }

    ret = read(fd, buffer, sizeof(buffer));
    if (ret <= 0) {
        printf("Error reading file\n");
        close(fd);
        return 1;
    }

    metadata_size = ret - sizeof(buffer);
    metadata = (char*)malloc(metadata_size);
    if (metadata == NULL) {
        printf("Error allocating memory\n");
        close(fd);
        return 1;
    }

    memcpy(metadata, buffer + sizeof(buffer), metadata_size);
    close(fd);

    printf("Metadata:\n");
    printf("%s", metadata);

    free(metadata);

    return 0;
}