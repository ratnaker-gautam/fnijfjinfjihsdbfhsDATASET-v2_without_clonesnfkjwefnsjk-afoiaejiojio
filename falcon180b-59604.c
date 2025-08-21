//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <string.h>
#include <math.h>

#define MAX_SAMPLES 100

struct sample {
    unsigned long long int timestamp;
    unsigned long long int ram_usage;
};

int main() {
    FILE *fp;
    char filename[100] = "ram_usage.txt";
    struct sample samples[MAX_SAMPLES];
    int num_samples = 0;
    unsigned long long int total_ram_usage = 0;
    double avg_ram_usage = 0.0;

    fp = fopen(filename, "a");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (1) {
        struct statvfs buf;
        if (statvfs("/dev/ram", &buf) == -1) {
            printf("Error getting RAM usage.\n");
            break;
        }

        unsigned long long int ram_usage = buf.f_blocks * buf.f_frsize;
        total_ram_usage += ram_usage;

        if (num_samples >= MAX_SAMPLES) {
            break;
        }

        samples[num_samples].timestamp = time(NULL);
        samples[num_samples].ram_usage = ram_usage;
        num_samples++;
    }

    fclose(fp);

    avg_ram_usage = (double)total_ram_usage / num_samples;

    printf("Average RAM usage: %.2f MB\n", avg_ram_usage / (1024 * 1024));

    return 0;
}