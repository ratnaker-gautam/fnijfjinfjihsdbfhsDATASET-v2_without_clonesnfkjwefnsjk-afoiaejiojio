//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_MEM 1000000 // maximum memory to monitor

// function to print the current memory usage
void print_memory_usage() {
    printf("Current memory usage: %d bytes\n", get_memory_usage());
}

// function to get the current memory usage
int get_memory_usage() {
    FILE *fp;
    char line[1024];
    int mem_usage = 0;

    // open /proc/self/status for reading
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        exit(1);
    }

    // read the VmSize line from the file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "VmSize:")!= NULL) {
            // extract the memory usage value
            sscanf(line, "VmSize: %d kB", &mem_usage);
            break;
        }
    }

    // close the file
    fclose(fp);

    // convert the memory usage from kilobytes to bytes
    mem_usage *= 1024;

    return mem_usage;
}

// function to check if the memory usage exceeds the maximum allowed
bool check_memory_usage() {
    int mem_usage = get_memory_usage();
    if (mem_usage > MAX_MEM) {
        printf("Warning: memory usage exceeds %d bytes\n", MAX_MEM);
        return true;
    } else {
        return false;
    }
}

// main function
int main() {
    while (true) {
        // check the memory usage every 5 seconds
        sleep(5);

        // print the current memory usage
        print_memory_usage();

        // check if the memory usage exceeds the maximum allowed
        if (check_memory_usage()) {
            // exit the program if the memory usage exceeds the maximum allowed
            exit(1);
        }
    }

    return 0;
}