//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <signal.h>
#include <time.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#define DELAY 2 // seconds
#define BUFFER_SIZE 256

// Function to get CPU usage
float get_cpu_usage() {
    long double a[4], b[4], loadavg;
    FILE *fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        perror("Error opening /proc/stat");
        return -1;
    }
  
    fscanf(fp, "cpu %Lf %Lf %Lf %Lf", &a[0], &a[1], &a[2], &a[3]);
    fclose(fp);
    sleep(DELAY);
  
    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        perror("Error opening /proc/stat");
        return -1;
    }
  
    fscanf(fp, "cpu %Lf %Lf %Lf %Lf", &b[0], &b[1], &b[2], &b[3]);
    fclose(fp);
  
    long double total_a = a[0] + a[1] + a[2] + a[3];
    long double total_b = b[0] + b[1] + b[2] + b[3];

    loadavg = (b[0] - a[0]) + (b[1] - a[1]); // User + Nice
    return (loadavg / (total_b - total_a)) * 100.0;
}

// Function to get a character from stdin without blocking
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(res == 1) {
        return ch; // Return the character
    }
    
    return 0; // No character pressed
}

// Main function
int main() {
    printf("CPU Usage Monitor\n");
    printf("Press 'q' to quit.\n");
    
    while (1) {
        // Check for user input
        if (kbhit() == 'q') {
            printf("\nExiting...\n");
            break;
        }

        float cpu_usage = get_cpu_usage();
        if (cpu_usage < 0) {
            printf("Error fetching CPU usage.\n");
            break;
        }
        printf("CPU Usage: %.2f%%\n", cpu_usage);
        
        // Sleep for a while before next reading
        sleep(DELAY);
    }

    return 0;
}