//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>
#include <time.h>

#define NUM_PROCS 5
#define DELAY 5
#define FREQUENCY 100
#define MAX_COUNTER 10000

int main() {
    int i;
    pid_t proc_id[NUM_PROCS];
    int status;
    int counter[NUM_PROCS];
    int max_counter = MAX_COUNTER;
    FILE *fp;
    char buf[20];
    time_t start_time, end_time;
    double elapsed_time;
    
    start_time = time(NULL);
    
    for (i = 0; i < NUM_PROCS; i++) {
        sprintf(buf, "proc%d.txt", i);
        fp = fopen(buf, "w");
        if (fp == NULL) {
            printf("Error opening file %s\n", buf);
            exit(1);
        }
        fclose(fp);
    }
    
    for (i = 0; i < NUM_PROCS; i++) {
        proc_id[i] = fork();
        if (proc_id[i] == 0) {
            while (1) {
                sprintf(buf, "proc%d.txt", i);
                fp = fopen(buf, "a");
                if (fp == NULL) {
                    printf("Error opening file %s\n", buf);
                    exit(1);
                }
                fprintf(fp, "CPU usage: %d%%\n", rand() % 100);
                fclose(fp);
                usleep(DELAY);
            }
        }
    }
    
    for (i = 0; i < NUM_PROCS; i++) {
        while (waitpid(proc_id[i], &status, WNOHANG) == 0) {
            sprintf(buf, "proc%d.txt", i);
            fp = fopen(buf, "r");
            if (fp == NULL) {
                printf("Error opening file %s\n", buf);
                exit(1);
            }
            fscanf(fp, "CPU usage: %d%%", &counter[i]);
            fclose(fp);
        }
    }
    
    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);
    printf("Elapsed time: %lf seconds\n", elapsed_time);
    
    for (i = 0; i < NUM_PROCS; i++) {
        sprintf(buf, "proc%d.txt", i);
        remove(buf);
    }
    
    return 0;
}