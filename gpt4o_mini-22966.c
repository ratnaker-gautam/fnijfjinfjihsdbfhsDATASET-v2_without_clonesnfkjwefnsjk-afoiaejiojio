//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <signal.h>

volatile sig_atomic_t running = 1;

void handleSignal(int signal) {
    running = 0;
}

void printCPUUsage() {
    FILE *fp;
    char buffer[128];
    unsigned long total_user, total_user_nice, total_sys, total_idle, total_iowait;
    unsigned long total;
    static unsigned long prev_total = 0, prev_idle = 0;

    // Command to read CPU usage
    fp = popen("mpstat 1 1 | grep -E 'Average' | awk '{print 100 - $NF}'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        double usage = strtod(buffer, NULL);
        printf("CPU Usage: %.2f%%\n", usage);
    }

    pclose(fp);
}

void logCPUUsageToFile(const char *filename) {
    FILE *logFile = fopen(filename, "a");
    if (logFile == NULL) {
        perror("Could not open log file");
        return;
    }

    FILE *fp;
    char buffer[128];
    
    // Read CPU usage using mpstat command
    fp = popen("mpstat 1 1 | grep -E 'Average' | awk '{print 100 - $NF}'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        fclose(logFile);
        return;
    }

    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        double usage = strtod(buffer, NULL);
        fprintf(logFile, "CPU Usage: %.2f%%\n", usage);
    }

    pclose(fp);
    fclose(logFile);
}

int main() {
    const char *logFileName = "cpu_usage.log";
    
    // Set up signal handling for clean exit
    signal(SIGINT, handleSignal);
    signal(SIGTERM, handleSignal);

    printf("Starting CPU Usage Monitor... Press Ctrl+C to stop.\n");

    // Monitor loop
    while (running) {
        printCPUUsage();
        logCPUUsageToFile(logFileName);
        sleep(5);  // Sleep for 5 seconds before the next measurement
    }

    printf("CPU Usage Monitor stopped.\n");
    return 0;
}