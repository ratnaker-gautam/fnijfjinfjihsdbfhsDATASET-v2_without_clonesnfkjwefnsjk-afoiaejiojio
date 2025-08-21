//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>

#define TOTAL_MEMORY (1024*1024)

int main() {
    int i;
    FILE *fp;
    char filename[200];
    struct statvfs buf;
    double used_memory = 0.0;
    double total_memory = 0.0;
    double free_memory = 0.0;

    printf("RAM Usage Monitor\n\n");
    printf("Press 'q' to quit\n");

    while(1) {
        system("clear");

        for(i=0; i<200; i++) {
            filename[i] = '\0';
        }

        printf("Enter filename (ex. /dev/shm): ");
        scanf("%s", filename);

        fp = fopen(filename, "r");

        if(fp == NULL) {
            printf("Error opening file\n");
            continue;
        }

        if(fstatvfs(fileno(fp), &buf) == -1) {
            printf("Error getting file status\n");
            fclose(fp);
            continue;
        }

        total_memory = buf.f_blocks * buf.f_frsize;
        used_memory = (double)buf.f_blocks - (double)buf.f_bfree;
        free_memory = buf.f_bavail * buf.f_frsize;

        printf("Total Memory: %.2f MB\n", total_memory/TOTAL_MEMORY);
        printf("Used Memory: %.2f MB\n", used_memory/TOTAL_MEMORY);
        printf("Free Memory: %.2f MB\n\n", free_memory/TOTAL_MEMORY);

        fclose(fp);

        usleep(500000);
    }

    return 0;
}