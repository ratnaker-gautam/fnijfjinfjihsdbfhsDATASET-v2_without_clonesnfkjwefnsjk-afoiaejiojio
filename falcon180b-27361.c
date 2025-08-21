//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: single-threaded
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint64_t total_ram;
    uint64_t free_ram;
    uint64_t used_ram;
} ram_info_t;

void print_ram_usage(ram_info_t* info) {
    uint64_t total_ram_gb = info->total_ram / (1024 * 1024 * 1024);
    uint64_t used_ram_gb = info->used_ram / (1024 * 1024 * 1024);
    uint64_t free_ram_gb = info->free_ram / (1024 * 1024 * 1024);

    printf("Total RAM: %.2f GB\n", total_ram_gb);
    printf("Used RAM: %.2f GB\n", used_ram_gb);
    printf("Free RAM: %.2f GB\n", free_ram_gb);
}

int main() {
    ram_info_t info;
    info.total_ram = 0;
    info.free_ram = 0;
    info.used_ram = 0;

    while(1) {
        FILE* f = fopen("/proc/meminfo", "r");
        if(f == NULL) {
            printf("Error: Could not open /proc/meminfo\n");
            exit(1);
        }

        char line[1024];
        while(fgets(line, 1024, f)!= NULL) {
            if(strstr(line, "MemTotal")!= NULL) {
                char* endptr;
                info.total_ram = strtoull(line, &endptr, 10);
            } else if(strstr(line, "MemFree")!= NULL) {
                char* endptr;
                info.free_ram = strtoull(line, &endptr, 10);
            } else if(strstr(line, "MemAvailable")!= NULL) {
                char* endptr;
                info.free_ram = strtoull(line, &endptr, 10);
            }
        }

        fclose(f);
        print_ram_usage(&info);
        sleep(5);
    }

    return 0;
}