//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>

#define BUFFER_SIZE 1024
#define NUM_EVENTS 1000

int main() {
    int fd, ret, i;
    char buffer[BUFFER_SIZE];
    struct timeval start, end;
    struct timespec time_now;
    FILE *log_file;
    char log_file_name[1024];

    // Initialize file descriptors
    fd = open("/dev/null", O_RDWR);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Create a log file name
    snprintf(log_file_name, sizeof(log_file_name), "/var/log/system_events.log");

    // Open log file for writing
    log_file = fopen(log_file_name, "w");
    if (log_file == NULL) {
        perror("fopen");
        exit(1);
    }

    // Set the start time
    gettimeofday(&start, NULL);

    // Log system events
    for (i = 0; i < NUM_EVENTS; i++) {
        if (i % 10 == 0) {
            printf(".");
            fflush(stdout);
        }

        // Simulate a system call or file operation
        switch (rand() % 4) {
            case 0:
                ret = chmod("test_file", S_IRUSR | S_IWUSR);
                if (ret == -1) {
                    perror("chmod");
                }
                break;
            case 1:
                ret = open("test_file", O_CREAT | O_RDWR, 0644);
                if (ret == -1) {
                    perror("open");
                }
                break;
            case 2:
                ret = close(fd);
                if (ret == -1) {
                    perror("close");
                }
                break;
            case 3:
                ret = gettimeofday(&time_now, NULL);
                if (ret == -1) {
                    perror("gettimeofday");
                }
                break;
        }

        // Convert time to string
        ctime_r(&time_now, buffer);
        buffer[24] = '\0';

        // Log event to log file
        fprintf(log_file, "%s %s %s\n", buffer, "System Event", "");
    }

    // Close log file
    fclose(log_file);

    // Set the end time
    gettimeofday(&end, NULL);

    // Calculate the duration
    timersub(&end, &start, &end);

    // Log duration to log file
    fprintf(log_file, "Duration: %ld\n", (long)end.tv_sec * 1000 + end.tv_usec / 1000);

    // Close file descriptors
    close(fd);

    // Clean up
    unlink(log_file_name);

    return 0;
}