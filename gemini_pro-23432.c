//GEMINI-pro DATASET v1.0 Category: System administration ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <sys/utsname.h>
#include <string.h>
#include <time.h>

// Custom data structure for system information
typedef struct sys_info {
    char hostname[128];
    char os_name[128];
    char os_version[128];
    char os_architecture[128];
    char processor[128];
    time_t uptime;
} sys_info_t;

// Function to get the system hostname
void get_hostname(sys_info_t *sys_info) {
    if (gethostname(sys_info->hostname, sizeof(sys_info->hostname)) == -1) {
        perror("Error getting hostname");
        exit(EXIT_FAILURE);
    }
}

// Function to get the OS name, version, and architecture
void get_os_info(sys_info_t *sys_info) {
    struct utsname buf;
    
    if (uname(&buf) == -1) {
        perror("Error getting OS information");
        exit(EXIT_FAILURE);
    }
    
    strcpy(sys_info->os_name, buf.sysname);
    strcpy(sys_info->os_version, buf.release);
    strcpy(sys_info->os_architecture, buf.machine);
}

// Function to get the processor information
void get_processor_info(sys_info_t *sys_info) {
    FILE *fp;
    char line[256];
    
    fp = fopen("/proc/cpuinfo", "r");
    if (fp == NULL) {
        perror("Error opening /proc/cpuinfo");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, "model name", 10) == 0) {
            strcpy(sys_info->processor, line + 12);
            break;
        }
    }
    
    fclose(fp);
}

// Function to get the system uptime
void get_uptime(sys_info_t *sys_info) {
    FILE *fp;
    char line[256];
    
    fp = fopen("/proc/uptime", "r");
    if (fp == NULL) {
        perror("Error opening /proc/uptime");
        exit(EXIT_FAILURE);
    }
    
    if (fgets(line, sizeof(line), fp) != NULL) {
        sys_info->uptime = strtol(line, NULL, 10);
    }
    
    fclose(fp);
}

// Main function
int main() {
    sys_info_t sys_info;
    
    get_hostname(&sys_info);
    get_os_info(&sys_info);
    get_processor_info(&sys_info);
    get_uptime(&sys_info);
    
    // Print the system information
    printf("Hostname: %s\n", sys_info.hostname);
    printf("OS Name: %s\n", sys_info.os_name);
    printf("OS Version: %s\n", sys_info.os_version);
    printf("OS Architecture: %s\n", sys_info.os_architecture);
    printf("Processor: %s\n", sys_info.processor);
    printf("Uptime: %ld seconds\n", sys_info.uptime);
    
    return 0;
}