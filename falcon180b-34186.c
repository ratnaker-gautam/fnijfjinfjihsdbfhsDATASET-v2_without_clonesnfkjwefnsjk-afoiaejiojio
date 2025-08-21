//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <unistd.h>

#define MEGABYTE (1024 * 1024)

struct memory_info {
    unsigned long total;
    unsigned long used;
    unsigned long free;
    unsigned long shared;
    unsigned long buffers;
    unsigned long cached;
};

int main(int argc, char *argv[]) {
    struct memory_info mem_info;
    struct statvfs fs_info;
    FILE *fp;
    char line[1024];
    char *token;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        i = 0;

        while (token!= NULL) {
            switch (i) {
                case 0:
                    mem_info.total = atoi(token);
                    break;
                case 1:
                    mem_info.used = atoi(token);
                    break;
                case 2:
                    mem_info.free = atoi(token);
                    break;
                case 3:
                    mem_info.shared = atoi(token);
                    break;
                case 4:
                    mem_info.buffers = atoi(token);
                    break;
                case 5:
                    mem_info.cached = atoi(token);
                    break;
                default:
                    break;
            }

            token = strtok(NULL, " ");
            i++;
        }

        printf("RAM usage at %s:\n", line);
        printf("Total: %lu MB\n", mem_info.total / MEGABYTE);
        printf("Used: %lu MB\n", mem_info.used / MEGABYTE);
        printf("Free: %lu MB\n", mem_info.free / MEGABYTE);
        printf("Shared: %lu MB\n", mem_info.shared / MEGABYTE);
        printf("Buffers: %lu MB\n", mem_info.buffers / MEGABYTE);
        printf("Cached: %lu MB\n", mem_info.cached / MEGABYTE);
        printf("\n");
    }

    fclose(fp);

    return 0;
}