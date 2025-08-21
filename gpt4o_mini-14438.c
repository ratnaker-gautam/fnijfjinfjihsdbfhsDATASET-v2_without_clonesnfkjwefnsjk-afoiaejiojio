//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <signal.h>
#include <time.h>

#define MAX_READINGS 10

// Structure for captured CPU info
typedef struct {
    time_t timestamp;
    double cpu_usage;
} CpuUsageReading;

// Array to store CPU usage readings
CpuUsageReading cpu_readings[MAX_READINGS];
int reading_count = 0;

// Function to calculate the CPU usage
double get_cpu_usage() {
    FILE *fp;
    unsigned long long idle_time, total_time;
    unsigned long long user, nice, system, irq, softirq, steal, guest, guest_nice;
    
    fp = fopen("/proc/stat", "r");
    if (!fp) {
        perror("Failed to open /proc/stat");
        exit(EXIT_FAILURE);
    }
    
    fscanf(fp, "cpu %llu %llu %llu %llu %llu %llu %llu %llu %llu", 
           &user, &nice, &system, &irq, &softirq, &steal, &guest, &guest_nice);
    
    fclose(fp);
    
    total_time = user + nice + system + irq + softirq + steal;
    idle_time = 0;  // Assuming only calculating user + nice + system for simplicity
    
    return 100.0 * (total_time - idle_time) / total_time; // CPU usage percentage
}

// Signal handler to gracefully terminate the program
void handle_sigint(int sig) {
    printf("\nSurvivor, you have chosen to halt the monitoring...\n");
    printf("Final readings:\n");
    for(int i = 0; i < reading_count; i++) {
        printf("Timestamp: %sCPU Usage: %.2f%%\n", ctime(&cpu_readings[i].timestamp), cpu_readings[i].cpu_usage);
    }
    exit(0);
}

// Function to log CPU readings to a file
void log_reading(CpuUsageReading reading) {
    FILE *log_file = fopen("cpu_usage_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "Time: %sCPU Usage: %.2f%%\n", ctime(&reading.timestamp), reading.cpu_usage);
        fclose(log_file);
    } else {
        perror("Could not open log file");
    }
}

// Main function to monitor CPU usage
int main() {
    signal(SIGINT, handle_sigint);
    
    printf("Welcome to the CPU Usage Monitor Simulator, Post-Apocalyptic Edition!\n");
    printf("Tracking CPU usage to survive the wasteland...\n");
    
    while (reading_count < MAX_READINGS) {
        printf("Scanning for CPU usage...\n");
        CpuUsageReading reading;
        reading.timestamp = time(NULL);
        reading.cpu_usage = get_cpu_usage();
        
        cpu_readings[reading_count++] = reading;
        log_reading(reading);
        
        printf("Current CPU usage: %.2f%%\n", reading.cpu_usage);
        sleep(1);  // Wait for a second before the next reading
    }
    
    // Ending the monitoring when we've reached the maximum readings
    printf("Maximum readings reached. Wrapping up...\n");
    handle_sigint(0);
    
    return 0;
}