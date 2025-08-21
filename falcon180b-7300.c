//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>

#define PROC_MEMINFO_PATH "/proc/self/status"
#define PROC_MEMINFO_LINE_LEN 1024

struct mem_info {
    char name[16];
    unsigned long long total;
    unsigned long long used;
    unsigned long long free;
    unsigned long long shared;
    unsigned long long buffers;
    unsigned long long cached;
};

static void get_mem_info(struct mem_info *info)
{
    FILE *fp;
    char line[PROC_MEMINFO_LINE_LEN];
    char *pos;
    int count = 0;

    fp = fopen(PROC_MEMINFO_PATH, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Failed to open %s\n", PROC_MEMINFO_PATH);
        exit(1);
    }

    while (fgets(line, PROC_MEMINFO_LINE_LEN, fp)!= NULL) {
        if (count == 0) {
            pos = strstr(line, "VmSize:");
            if (pos!= NULL) {
                sscanf(pos, "VmSize:%*s %*s %lu kB", &info->total);
            }
        } else if (count == 1) {
            pos = strstr(line, "VmRSS:");
            if (pos!= NULL) {
                sscanf(pos, "VmRSS:%*s %*s %lu kB", &info->used);
            }
        } else if (count == 2) {
            pos = strstr(line, "VmData:");
            if (pos!= NULL) {
                sscanf(pos, "VmData:%*s %*s %lu kB", &info->free);
            }
        } else if (count == 3) {
            pos = strstr(line, "VmStk:");
            if (pos!= NULL) {
                sscanf(pos, "VmStk:%*s %*s %lu kB", &info->shared);
            }
        } else if (count == 4) {
            pos = strstr(line, "VmExe:");
            if (pos!= NULL) {
                sscanf(pos, "VmExe:%*s %*s %lu kB", &info->buffers);
            }
        } else if (count == 5) {
            pos = strstr(line, "VmLib:");
            if (pos!= NULL) {
                sscanf(pos, "VmLib:%*s %*s %lu kB", &info->cached);
            }
        }
        count++;
    }

    fclose(fp);
}

int main(int argc, char *argv[])
{
    struct mem_info info;
    unsigned long long total, used, free, shared, buffers, cached;
    int i;

    get_mem_info(&info);

    total = info.total;
    used = info.used;
    free = info.free;
    shared = info.shared;
    buffers = info.buffers;
    cached = info.cached;

    printf("RAM usage:\n");
    printf("Total: %10lu kB\n", total);
    printf("Used: %10lu kB\n", used);
    printf("Free: %10lu kB\n", free);
    printf("Shared: %10lu kB\n", shared);
    printf("Buffers: %10lu kB\n", buffers);
    printf("Cached: %10lu kB\n", cached);

    return 0;
}