//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>

#define BUF_SIZE 1024

int main() {
    FILE *procfile;
    char path[BUF_SIZE];
    char buf[BUF_SIZE];
    int i, numprocs = 0;
    char *token;
    float cpu_usage = 0;

    // Open the proc file for reading
    snprintf(path, BUF_SIZE, "/proc/%d/stat", getpid());
    procfile = fopen(path, "r");
    if (procfile == NULL) {
        printf("Error: Could not open /proc/%d/stat\n", getpid());
        exit(1);
    }

    // Read the CPU usage from the proc file
    while (fgets(buf, BUF_SIZE, procfile)!= NULL) {
        numprocs++;
        if (numprocs == 2) {
            token = strtok(buf, " ");
            while (token!= NULL) {
                if (strcmp(token, "cpu") == 0) {
                    token = strtok(NULL, " ");
                    cpu_usage = atof(token);
                    break;
                }
                token = strtok(NULL, " ");
            }
            break;
        }
    }

    fclose(procfile);

    // Print the CPU usage in a romantic style
    printf("My dear, my love for you is like the CPU usage of this program.\n");
    printf("It fluctuates between 0 and 100, just like my heart beats for you.\n");
    printf("Currently, the CPU usage is at %.2f%%\n", cpu_usage);

    return 0;
}