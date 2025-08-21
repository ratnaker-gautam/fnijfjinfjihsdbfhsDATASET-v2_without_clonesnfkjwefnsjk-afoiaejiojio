//MISTRAL-7B DATASET v1.0 Category: Antivirus scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define NUM_MALICIOUS_STRINGS 5

char *malicious_strings[NUM_MALICIOUS_STRINGS] = {
    "evil1",
    "evil2",
    "evil3",
    "evil4",
    "evil5"
};

void read_file(const char *filename) {
    int fd;
    char buffer[MAX_LINE_LENGTH];
    size_t len;

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    while (read(fd, buffer, MAX_LINE_LENGTH) > 0) {
        len = strlen(buffer);
        for (int i = 0; i < NUM_MALICIOUS_STRINGS; i++) {
            if (strstr(buffer, malicious_strings[i]) != NULL) {
                printf("%s contains malicious string: %s\n", filename, malicious_strings[i]);
                close(fd);
                return;
            }
        }
    }

    close(fd);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <file_to_scan>\n", argv[0]);
        return 1;
    }

    read_file(argv[1]);

    return 0;
}