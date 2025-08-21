//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>

#define BUFFER_SIZE 1024 // 1KB buffer size

int main() {
    char buffer[BUFFER_SIZE]; // buffer to hold data
    FILE *fp; // file pointer
    int i = 0; // loop counter
    int interval = 5; // time interval in seconds
    struct sysinfo info; // system information struct

    // get initial RAM usage
    sysinfo(&info);
    unsigned long long initial_ram = info.totalram * info.mem_unit;

    // open file for writing
    fp = fopen("ram_usage.txt", "w");
    if (fp == NULL) {
        printf("Error opening file for writing.\n");
        return 1;
    }

    // write header to file
    fprintf(fp, "Time (s)\tRAM Usage (KB)\n");

    while (1) {
        // get current RAM usage
        sysinfo(&info);
        unsigned long long current_ram = info.totalram * info.mem_unit;

        // calculate RAM usage difference
        unsigned long long ram_diff = current_ram - initial_ram;

        // convert RAM usage to KB
        ram_diff /= 1024;

        // write data to file
        fprintf(fp, "%d\t%llu\n", i, ram_diff);

        // clear buffer
        memset(buffer, 0, BUFFER_SIZE);

        // read file into buffer
        fseek(fp, 0, SEEK_SET);
        fread(buffer, BUFFER_SIZE, 1, fp);

        // print data to console
        printf("%s", buffer);

        // wait for specified interval
        sleep(interval);

        // increment loop counter
        i++;
    }

    fclose(fp);
    return 0;
}