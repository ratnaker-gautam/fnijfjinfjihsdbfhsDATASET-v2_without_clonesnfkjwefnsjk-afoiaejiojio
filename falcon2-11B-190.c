//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

void scanFile(const char *fileName) {
    int fd;
    struct stat fileInfo;

    fd = open(fileName, O_RDONLY);
    if (fd == -1) {
        printf("Error opening file %s\n", fileName);
        return;
    }

    if (fstat(fd, &fileInfo) == -1) {
        printf("Error getting file information\n");
        close(fd);
        return;
    }

    if (fileInfo.st_size < 1000) {
        printf("%s is too small\n", fileName);
        close(fd);
        return;
    }

    char buffer[1000];
    memset(buffer, 0, sizeof(buffer));
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer));
    close(fd);

    if (bytesRead == -1) {
        printf("Error reading file %s\n", fileName);
        return;
    }

    for (int i = 0; i < bytesRead; i++) {
        if (buffer[i] == 0x4D) {
            if (buffer[i+1] == 0x5A) {
                if (buffer[i+2] == 0x5A) {
                    printf("Virus found in %s\n", fileName);
                    return;
                }
            }
        }
    }

    printf("%s is clean\n", fileName);
}

int main() {
    scanFile("virus.exe");
    scanFile("clean.exe");
    scanFile("malware.exe");

    return 0;
}