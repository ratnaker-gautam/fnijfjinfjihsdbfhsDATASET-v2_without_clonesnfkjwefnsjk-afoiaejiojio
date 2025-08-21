//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    // Open the /proc/stat file
    int fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Read the first line of the file
    char buf[1024];
    ssize_t nread = read(fd, buf, sizeof(buf) - 1);
    if (nread == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    buf[nread] = '\0';

    // Parse the first line of the file
    char *fields[10];
    int num_fields = 0;
    char *field = strtok(buf, " ");
    while (field != NULL) {
        fields[num_fields++] = field;
        field = strtok(NULL, " ");
    }

    // Check that we have at least 10 fields
    if (num_fields < 10) {
        fprintf(stderr, "Error: /proc/stat file does not have enough fields\n");
        exit(EXIT_FAILURE);
    }

    // Get the total CPU time
    unsigned long long total_cpu_time = 0;
    for (int i = 1; i < num_fields; i++) {
        total_cpu_time += strtoull(fields[i], NULL, 10);
    }

    // Sleep for 1 second
    sleep(1);

    // Re-open the /proc/stat file
    close(fd);
    fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Read the first line of the file
    nread = read(fd, buf, sizeof(buf) - 1);
    if (nread == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    buf[nread] = '\0';

    // Parse the first line of the file
    num_fields = 0;
    field = strtok(buf, " ");
    while (field != NULL) {
        fields[num_fields++] = field;
        field = strtok(NULL, " ");
    }

    // Check that we have at least 10 fields
    if (num_fields < 10) {
        fprintf(stderr, "Error: /proc/stat file does not have enough fields\n");
        exit(EXIT_FAILURE);
    }

    // Get the new total CPU time
    unsigned long long new_total_cpu_time = 0;
    for (int i = 1; i < num_fields; i++) {
        new_total_cpu_time += strtoull(fields[i], NULL, 10);
    }

    // Calculate the CPU usage
    double cpu_usage = (double)(new_total_cpu_time - total_cpu_time) / (double)sysconf(_SC_CLK_TCK);

    // Print the CPU usage
    printf("CPU usage: %.1f%%\n", cpu_usage * 100);

    // Close the /proc/stat file
    close(fd);

    return 0;
}