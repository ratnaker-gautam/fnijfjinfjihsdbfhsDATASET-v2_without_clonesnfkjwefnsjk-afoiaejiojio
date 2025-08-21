//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>

#define TRUE 1
#define FALSE 0
#define SECONDS 1000000 // 1 second in microseconds

// Function to get the current temperature in Celsius
float get_temperature() {
    FILE *fp;
    char line[100];
    float temp = 0;
    fp = popen("vcgencmd measure_temp", "r");
    if (fp!= NULL) {
        fgets(line, sizeof(line), fp);
        temp = atof(line);
        pclose(fp);
    }
    return temp / 1000; // Convert to Celsius
}

// Function to get the current CPU usage percentage
int get_cpu_usage() {
    FILE *fp;
    char line[100];
    int cpu_usage = 0;
    fp = popen("top -bn1 | grep \"Cpu(s)\" | sed \"s/.*, *\\([0-9.]*\\)%* id.*/\\1/\"", "r");
    if (fp!= NULL) {
        fgets(line, sizeof(line), fp);
        cpu_usage = atoi(line);
        pclose(fp);
    }
    return cpu_usage;
}

// Function to get the current memory usage percentage
int get_memory_usage() {
    FILE *fp;
    char line[100];
    int memory_usage = 0;
    fp = popen("free | awk 'NR==2{printf \"%.2f\", $3*100/$2 }'", "r");
    if (fp!= NULL) {
        fgets(line, sizeof(line), fp);
        memory_usage = atoi(line);
        pclose(fp);
    }
    return memory_usage;
}

// Function to display the current temperature, CPU usage and memory usage
void display_stats() {
    float temperature = get_temperature();
    int cpu_usage = get_cpu_usage();
    int memory_usage = get_memory_usage();

    printf("Temperature: %.2f°C\n", temperature);
    printf("CPU Usage: %d%%\n", cpu_usage);
    printf("Memory Usage: %d%%\n", memory_usage);
}

// Function to monitor the temperature, CPU usage and memory usage every second
void monitor() {
    while (TRUE) {
        display_stats();
        usleep(SECONDS);
    }
}

int main() {
    monitor();
    return 0;
}