//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <string.h>
#include <time.h>
#include <signal.h>

#define THRESHOLD 80

char *ram_usage_msg;
size_t msg_len;

void print_ram_usage(void) {
    struct sysinfo info;
    sysinfo(&info);

    int percent = (int)((info.totalram - info.freeram) * 100.0 / info.totalram);

    if (percent >= THRESHOLD) {
        if (msg_len > strlen(ram_usage_msg)) {
            free(ram_usage_msg);
        }

        ram_usage_msg = malloc(strlen("The digital dragon is growing hungrier!") + percent * 0.03 * 10);
        sprintf(ram_usage_msg, "The digital dragon is growing hungrier! %.2f%% RAM usage", (float)percent / 100.0);
        msg_len = strlen(ram_usage_msg);
    }

    printf("\033[1;1H\033[2J"); // clear terminal
    printf("%s\nRAM usage: %.2f%%\n", ram_usage_msg, (float)percent / 100.0);
}

void sigint_handler(int signum) {
    free(ram_usage_msg);
    exit(0);
}

int main() {
    signal(SIGINT, sigint_handler);

    ram_usage_msg = malloc(strlen("The digital dragon is awake!"));
    strcpy(ram_usage_msg, "The digital dragon is awake!");
    msg_len = strlen(ram_usage_msg);

    while (1) {
        print_ram_usage();
        sleep(1);
    }

    return 0;
}