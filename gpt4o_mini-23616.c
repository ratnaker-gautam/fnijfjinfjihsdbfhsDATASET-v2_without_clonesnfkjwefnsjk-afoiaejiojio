//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <sys/sysinfo.h>

// Function to get the system uptime
long get_system_uptime() {
    struct sysinfo sys_info;
    if (sysinfo(&sys_info) != 0) {
        perror("sysinfo");
        return -1;
    }
    return sys_info.uptime; // uptime in seconds
}

// Function to get the disk space usage
void get_disk_usage(const char *path) {
    struct statvfs stat;
    if (statvfs(path, &stat) != 0) {
        perror("statvfs");
        return;
    }
    unsigned long total = stat.f_blocks * stat.f_frsize;
    unsigned long free = stat.f_bfree * stat.f_frsize;
    unsigned long used = total - free;
    printf("Disk Usage of %s:\n", path);
    printf("Total: %lu bytes\n", total);
    printf("Used: %lu bytes\n", used);
    printf("Free: %lu bytes\n\n", free);
}

// Function to read boot time from /proc/stat
void print_boot_time() {
    FILE *file = fopen("/proc/stat", "r");
    if (file == NULL) {
        perror("fopen");
        return;
    }
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        if (strncmp(buffer, "btime", 5) == 0) {
            long boot_time = atol(buffer + 6); // Parsing the boot time
            printf("Boot Time (epoch): %ld\n", boot_time);
            break;
        }
    }
    fclose(file);
}

// Function to log system information
void log_system_info() {
    FILE *log_file = fopen("system_info.log", "a");
    if (log_file == NULL) {
        perror("fopen");
        return;
    }
    long uptime = get_system_uptime();
    if (uptime != -1) {
        fprintf(log_file, "System Uptime: %ld seconds\n", uptime);
    }
    
    get_disk_usage("/");
    
    fprintf(log_file, "\n");
    fclose(log_file);
}

// Function to check startup services
void check_startup_services() {
    printf("Checking startup services...\n");
    FILE *file = popen("systemctl list-unit-files --type=service --state=enabled", "r");
    if (file == NULL) {
        perror("popen");
        return;
    }
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }
    pclose(file);
}

// Main function
int main() {
    printf("=== System Boot Optimizer ===\n");
    
    print_boot_time();
    
    log_system_info();

    check_startup_services();
    
    printf("Boot optimization analysis completed.\n");
    
    return 0;
}