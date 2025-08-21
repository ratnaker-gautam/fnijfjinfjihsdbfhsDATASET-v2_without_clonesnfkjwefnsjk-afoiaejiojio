//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define CHECK_INTERVAL 5 // in seconds
#define THRESHOLD 80 // CPU usage threshold percentage

// Function to get CPU usage as a percentage
float get_cpu_usage(void) {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return ((float)usage.ru_utime.tv_sec + (float)usage.ru_stime.tv_sec) / (float)CHECK_INTERVAL * 100;
}

// Function to play an alert sound
void play_sound(void) {
    system("afplay alert.mp3");
}

int main(void) {
    float cpu_usage;
    struct itimerval timer;
    FILE *fp;
    
    // Open the log file
    fp = fopen("cpu_usage.log", "a");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    
    // Initialize the timer
    timer.it_interval.tv_sec = CHECK_INTERVAL;
    timer.it_interval.tv_usec = 0;
    timer.it_value.tv_sec = CHECK_INTERVAL;
    timer.it_value.tv_usec = 0;
    setitimer(ITIMER_REAL, &timer, NULL);
    
    // Main loop
    while (1) {
        cpu_usage = get_cpu_usage();
        fprintf(fp, "CPU usage: %.2f%%\n", cpu_usage);
        fflush(fp);
        
        if (cpu_usage >= THRESHOLD) {
            play_sound();
        }
        
        // Sleep for the remaining time until the next check
        struct timeval sleep_time;
        sleep_time.tv_sec = timer.it_interval.tv_sec;
        sleep_time.tv_usec = timer.it_interval.tv_usec;
        select(0, NULL, NULL, NULL, &sleep_time);
    }
    
    return 0;
}