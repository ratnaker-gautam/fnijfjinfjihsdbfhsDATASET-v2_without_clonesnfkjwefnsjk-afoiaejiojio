//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <sys/time.h>

// Function to get current time in seconds
double get_current_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec / 1000000.0;
}

// Function to get total physical memory in MB
double get_total_memory() {
    struct sysinfo info;
    sysinfo(&info);
    return (double)info.totalram / (1024*1024);
}

// Function to get free physical memory in MB
double get_free_memory() {
    struct sysinfo info;
    sysinfo(&info);
    return (double)info.freeram / (1024*1024);
}

// Function to get used physical memory in MB
double get_used_memory() {
    struct sysinfo info;
    sysinfo(&info);
    return (double)info.totalram - (double)info.freeram / (1024*1024);
}

// Main function to monitor RAM usage
int main() {
    double total_memory = get_total_memory();
    double free_memory = get_free_memory();
    double used_memory = get_used_memory();

    double start_time = get_current_time();
    while(1) {
        double current_time = get_current_time();
        double elapsed_time = current_time - start_time;

        double current_total_memory = get_total_memory();
        double current_free_memory = get_free_memory();
        double current_used_memory = get_used_memory();

        printf("\rTotal Memory: %.2f MB | Free Memory: %.2f MB | Used Memory: %.2f MB | Elapsed Time: %.2f s",
               current_total_memory, current_free_memory, current_used_memory, elapsed_time);
        fflush(stdout);

        if(elapsed_time >= 5.0) {
            printf("\n");
            start_time = get_current_time();
        }
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}