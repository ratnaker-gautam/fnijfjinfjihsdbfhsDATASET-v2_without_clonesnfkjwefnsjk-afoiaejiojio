//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_ITERATIONS 1000000000
#define SLEEP_TIME 1

int main() {
    int i;
    struct rusage usage;
    struct timeval start, end;
    
    getrusage(RUSAGE_SELF, &usage);
    
    printf("Welcome to the CPU Usage Monitor!\n");
    printf("Let's start with some idle time.\n");
    
    for (i = 0; i < MAX_ITERATIONS; i++) {
        usleep(SLEEP_TIME);
    }
    
    getrusage(RUSAGE_SELF, &usage);
    gettimeofday(&end, NULL);
    timersub(&end, &start, &end);
    
    printf("Idle time: %d seconds\n", end.tv_sec + end.tv_usec/1000000);
    
    printf("Now let's do some work!\n");
    
    for (i = 0; i < MAX_ITERATIONS; i++) {
        int j = 0;
        while (j++ < 1000000) {
            ;
        }
    }
    
    getrusage(RUSAGE_SELF, &usage);
    gettimeofday(&end, NULL);
    timersub(&end, &start, &end);
    
    printf("Work time: %d seconds\n", end.tv_sec + end.tv_usec/1000000);
    
    printf("And now for some fun facts about CPU usage!\n");
    
    printf("Did you know that the first CPU was invented in 1971 by Intel?\n");
    printf("Or that the fastest CPU in the world can perform over 500 trillion calculations per second?\n");
    printf("And did you know that the human brain has a processing power of about 10 teraflops, which is pretty impressive!\n");
    
    return 0;
}