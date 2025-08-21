//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <inttypes.h>

#define BUFSIZE 1024
#define STAT_INTERVAL 1
#define IDLE_THREAD_NAME "swapper"

int main() {
    int fd;
    char buf[BUFSIZE];
    char *ptr;
    uint64_t user = 0, nice = 0, system = 0, idle = 0;
    uint64_t user_prev = 0, nice_prev = 0, system_prev = 0, idle_prev = 0;
    double cpu_usage = 0;

    // Open "/proc/stat" file
    fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read "/proc/stat" file and parse CPU usage statistics
    while (1) {
        sleep(STAT_INTERVAL);

        int n = read(fd, buf, BUFSIZE);
        if (n == -1) {
            perror("read");
            return EXIT_FAILURE;
        }

        // Parse CPU usage statistics line
        ptr = strstr(buf, "cpu ");
        if (ptr != NULL) {
            sscanf(ptr, "cpu %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64,
                   &user, &nice, &system, &idle);
        }

        // Calculate CPU usage
        cpu_usage = 100.0 * ((user - user_prev) + (nice - nice_prev) +
                              (system - system_prev)) /
                              ((user - user_prev) + (nice - nice_prev) +
                               (system - system_prev) + (idle - idle_prev));

        // Print CPU usage
        printf("CPU Usage: %.2f%%\n", cpu_usage);

        // Update previous values
        user_prev = user;
        nice_prev = nice;
        system_prev = system;
        idle_prev = idle;
    }

    // Close "/proc/stat" file
    close(fd);

    return EXIT_SUCCESS;
}