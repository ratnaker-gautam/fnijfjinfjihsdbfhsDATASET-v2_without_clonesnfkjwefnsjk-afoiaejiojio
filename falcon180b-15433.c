//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/statvfs.h>

#define MAX_PROCESS_NAME_LEN 16

typedef struct {
    char process_name[MAX_PROCESS_NAME_LEN];
    unsigned long long total_memory;
    unsigned long long resident_memory;
    double memory_usage;
} process_info_t;

void get_process_info(process_info_t *info) {
    FILE *fp;
    char line[1024];
    char *token;
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ": ");
        if (token!= NULL && strcmp(token, "Name:") == 0) {
            strncpy(info->process_name, line + strlen("Name: "), MAX_PROCESS_NAME_LEN - 1);
            info->process_name[MAX_PROCESS_NAME_LEN - 1] = '\0';
        } else if (token!= NULL && strcmp(token, "VmSize:") == 0) {
            info->total_memory = strtoull(line + strlen("VmSize: "), NULL, 10);
        } else if (token!= NULL && strcmp(token, "VmRSS:") == 0) {
            info->resident_memory = strtoull(line + strlen("VmRSS: "), NULL, 10);
        }
    }
    fclose(fp);
    info->memory_usage = (double)info->resident_memory / info->total_memory * 100.0;
}

void print_process_info(process_info_t *info) {
    printf("Process Name: %s\n", info->process_name);
    printf("Total Memory: %llu bytes\n", info->total_memory);
    printf("Resident Memory: %llu bytes\n", info->resident_memory);
    printf("Memory Usage: %.2f%%\n", info->memory_usage);
}

int main(int argc, char **argv) {
    process_info_t info;
    get_process_info(&info);
    printf("RAM Usage Monitor\n");
    printf("=================\n");
    print_process_info(&info);
    return 0;
}