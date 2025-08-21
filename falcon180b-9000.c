//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

//Define the file path of /proc/stat
#define PROC_STAT_FILE "/proc/stat"

//Define the number of CPU cores
#define NUM_CPUS 8

//Define the structure of the /proc/stat file
typedef struct {
    unsigned long user;
    unsigned long nice;
    unsigned long system;
    unsigned long idle;
    unsigned long iowait;
    unsigned long irq;
    unsigned long softirq;
    unsigned long steal;
    unsigned long guest;
    unsigned long guest_nice;
} proc_stat_t;

//Function to read the /proc/stat file and return the data
proc_stat_t read_proc_stat() {
    proc_stat_t stat;
    int fd = open(PROC_STAT_FILE, O_RDONLY);
    if (fd == -1) {
        printf("Error: could not open /proc/stat\n");
        exit(1);
    }
    if (read(fd, &stat, sizeof(proc_stat_t))!= sizeof(proc_stat_t)) {
        printf("Error: could not read /proc/stat\n");
        exit(1);
    }
    close(fd);
    return stat;
}

//Function to print the CPU usage for each core
void print_cpu_usage(proc_stat_t stat) {
    printf("CPU Usage:\n");
    printf("Core | User | Nice | System | Idle | IOWait | IRQ | SoftIRQ | Steal | Guest | GuestNice\n");
    for (int i = 0; i < NUM_CPUS; i++) {
        printf("%d | %lu | %lu | %lu | %lu | %lu | %lu | %lu | %lu | %lu | %lu\n", i, stat.user - stat.idle, stat.nice - stat.idle, stat.system - stat.idle, stat.idle, stat.iowait, stat.irq, stat.softirq, stat.steal, stat.guest, stat.guest_nice);
    }
}

//Main function
int main() {
    proc_stat_t stat = read_proc_stat();
    print_cpu_usage(stat);
    return 0;
}