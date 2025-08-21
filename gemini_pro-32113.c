//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define KB 1024L
#define MB (KB * 1024L)
#define GB (MB * 1024L)

struct mem_info {
    long int total;
    long int free;
    long int used;
    long int shared;
    long int buffers;
};

int get_mem_info(struct mem_info *mi) {
    FILE *fp;
    char line[1024];
    char *key, *value;

    fp = fopen("/proc/meminfo", "r");
    if (!fp) {
        return -1;
    }

    while (fgets(line, sizeof(line), fp)) {
        key = strtok(line, ":");
        value = strtok(NULL, ":");

        if (!key || !value) {
            continue;
        }

        if (!strcmp(key, "MemTotal")) {
            mi->total = atoll(value) * KB;
        } else if (!strcmp(key, "MemFree")) {
            mi->free = atoll(value) * KB;
        } else if (!strcmp(key, "MemAvailable")) {
            mi->free = atoll(value) * KB;
        } else if (!strcmp(key, "MemUsed")) {
            mi->used = mi->total - mi->free;
        } else if (!strcmp(key, "SharedMem")) {
            mi->shared = atoll(value) * KB;
        } else if (!strcmp(key, "Buffers")) {
            mi->buffers = atoll(value) * KB;
        }
    }

    fclose(fp);

    return 0;
}

int main() {
    struct mem_info mi;
    long int total_ram, free_ram, used_ram;

    if (get_mem_info(&mi) == -1) {
        perror("Error getting memory info");
        return EXIT_FAILURE;
    }

    total_ram = mi.total;
    free_ram = mi.free;
    used_ram = mi.used;

    printf("Total RAM: %.2f GB\n", (double)total_ram / GB);
    printf("Free RAM: %.2f GB\n", (double)free_ram / GB);
    printf("Used RAM: %.2f GB\n", (double)used_ram / GB);

    return EXIT_SUCCESS;
}