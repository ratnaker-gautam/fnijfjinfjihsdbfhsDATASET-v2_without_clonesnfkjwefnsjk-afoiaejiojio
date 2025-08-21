//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <time.h>

#define CPU_USAGE_SAMPLE 5
#define REFRESH_INTERVAL 1

void displayCPUUsage(double usage) {
    printf("\n===================================\n");
    printf("🎉 Hooray! It's CPU Usage Time! 🎉\n");
    printf("Current CPU Usage: %.2f%%\n", usage);
    printf("===================================\n");
}

double calculateCPUUsage(struct sysinfo *info_start, struct sysinfo *info_end) {
    double total_start = info_start->loads[0];
    double total_end = info_end->loads[0];
    double usage = (total_end - total_start) / CPU_USAGE_SAMPLE * 100.0 / 1024.0;

    return usage < 0 ? 0.0 : usage;
}

void fetchSystemInfo(struct sysinfo *info) {
    if (sysinfo(info) != 0) {
        perror("Unable to fetch system information");
        exit(EXIT_FAILURE);
    }
}

void printUsageHeader() {
    printf("===========================\n");
    printf("💻 Welcome to CPU Monitor! 💻\n");
    printf("===========================\n");
}

void waitFor(float seconds) {
    struct timespec req = {0};
    req.tv_sec = (int) seconds;
    req.tv_nsec = (seconds - req.tv_sec) * 1e9;
    nanosleep(&req, (struct timespec *)NULL);
}

int main() {
    struct sysinfo info_start, info_end;
    double cpu_usage;
    
    printUsageHeader();

    for (int i = 0; i < CPU_USAGE_SAMPLE; i++) {
        fetchSystemInfo(&info_start);
        waitFor(REFRESH_INTERVAL);
        fetchSystemInfo(&info_end);
        
        cpu_usage = calculateCPUUsage(&info_start, &info_end);
        displayCPUUsage(cpu_usage);
    }

    printf("✨ Thank you for using CPU Monitor! ✨\n");
    printf("Goodbye and have a productive day! 🌈\n");

    return 0;
}