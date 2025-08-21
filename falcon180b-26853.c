//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <sys/time.h>

#define BUFF_SIZE 1024

typedef struct {
    char* name;
    int id;
    int size;
} process;

void get_processes(process* procs, int* num_procs) {
    FILE* file = fopen("/proc/self/status", "r");
    char line[BUFF_SIZE];

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    *num_procs = 0;

    while (fgets(line, BUFF_SIZE, file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            procs[*num_procs].name = strdup(line + 6);
        } else if (strncmp(line, "State:", 6) == 0) {
            procs[*num_procs].id = atoi(line + 7);
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            procs[*num_procs].size = atoi(line + 9);
        }

        (*num_procs)++;
    }

    fclose(file);
}

void get_ram_usage() {
    struct statvfs buf;

    if (statvfs("/", &buf) == -1) {
        printf("Error getting file system information\n");
        exit(1);
    }

    printf("Total RAM: %ld bytes\n", buf.f_blocks * buf.f_frsize);
    printf("Used RAM: %ld bytes\n", (buf.f_blocks - buf.f_bavail) * buf.f_frsize);
    printf("Free RAM: %ld bytes\n", buf.f_bavail * buf.f_frsize);
}

int main() {
    process procs[100];
    int num_procs = 0;

    get_processes(procs, &num_procs);

    printf("Processes running:\n");

    for (int i = 0; i < num_procs; i++) {
        printf("%s (PID %d) using %d bytes of memory\n", procs[i].name, procs[i].id, procs[i].size);
    }

    get_ram_usage();

    return 0;
}