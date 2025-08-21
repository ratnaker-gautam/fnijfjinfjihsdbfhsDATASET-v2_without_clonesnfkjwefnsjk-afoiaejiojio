//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#define BUFSIZE 1024

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <url>\n", argv[0]);
        exit(1);
    }

    char *url = argv[1];
    char buf[BUFSIZE];
    int fd;
    int i;
    int count = 0;
    int last_status = 0;
    time_t last_time = time(NULL);

    while (1) {
        // Open the URL
        fd = open(url, O_RDONLY);
        if (fd < 0) {
            perror("open");
            exit(1);
        }

        // Read the header
        for (i = 0; i < BUFSIZE; i++) {
            int c = read(fd, &buf[i], 1);
            if (c <= 0) {
                break;
            }
            if (buf[i] == '\n') {
                break;
            }
        }

        // Close the URL
        close(fd);

        // Parse the header
        char *status = strstr(buf, "HTTP/1.1 ");
        if (!status) {
            perror("strstr");
            exit(1);
        }
        status += 9;
        int status_code = atoi(status);

        // Check the status code
        if (status_code != 200) {
            count++;
            if (status_code != last_status) {
                time_t now = time(NULL);
                printf("%s: %d %s\n", url, status_code, ctime(&now));
            }
            last_status = status_code;
        } else {
            last_status = 0;
        }

        // Update the last time
        last_time = time(NULL);

        // Sleep for 5 seconds
        sleep(5);
    }

    return 0;
}