//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <time.h>

#define INTERVAL_SEC 1
#define INTERVAL_USEC 0

void sig_handler(int signum) {
    if (signum == SIGALRM) {
        printf("Temperature: %d\n", get_temperature());
        alarm(INTERVAL_SEC);
    }
}

int get_temperature() {
    FILE *fp;
    char line[1024];
    int temp = -1;

    fp = popen("vcgencmd measure_temp", "r");
    if (fp == NULL) {
        printf("Error: Failed to run vcgencmd.\n");
        return temp;
    }

    if (fgets(line, sizeof(line), fp) == NULL) {
        printf("Error: Failed to get temperature.\n");
    } else {
        temp = atoi(line);
        printf("Raw temperature: %d\n", temp);
    }

    pclose(fp);
    return temp;
}

int main(int argc, char *argv[]) {
    signal(SIGALRM, sig_handler);
    alarm(INTERVAL_SEC);

    while (1) {
        pause();
    }

    return 0;
}