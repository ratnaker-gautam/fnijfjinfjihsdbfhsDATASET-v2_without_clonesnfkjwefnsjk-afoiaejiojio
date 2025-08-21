//GEMINI-pro DATASET v1.0 Category: File handling ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define SECRET_FILE "/tmp/super_secret_file.txt"

int main() {
    // Open the secret file for writing. If it doesn't exist, create it.
    int fd = open(SECRET_FILE, O_WRONLY | O_CREAT, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Write some random data to the file.
    char buf[1024];
    int i;
    for (i = 0; i < 1024; i++) {
        buf[i] = 'a' + (rand() % 26);
    }
    if (write(fd, buf, 1024) < 0) {
        perror("write");
        return 1;
    }

    // Close the file.
    if (close(fd) < 0) {
        perror("close");
        return 1;
    }

    // Open the secret file for reading.
    fd = open(SECRET_FILE, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Read the data from the file.
    if (read(fd, buf, 1024) < 0) {
        perror("read");
        return 1;
    }

    // Close the file.
    if (close(fd) < 0) {
        perror("close");
        return 1;
    }

    // Print the data from the file.
    for (i = 0; i < 1024; i++) {
        printf("%c", buf[i]);
    }

    return 0;
}