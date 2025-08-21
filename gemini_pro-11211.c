//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define ASCII_LEN 95
#define MAX_CPU_USAGE 100.0
#define MIN_CPU_USAGE 0.0

#define HTOP_CMD "htop -d 0.1"

void handle_signal(int sig) {
    signal(sig, SIG_IGN);
    printf("\nCaught SIGINT. Exiting gracefully...\n");
    exit(0);
}

void draw_cpu_bar(double cpu_usage) {
    printf("[");

    int filled_bars = (int)(cpu_usage / MAX_CPU_USAGE * ASCII_LEN);

    for (int i = 0; i < filled_bars; i++) {
        printf("=");
    }

    for (int i = filled_bars; i < ASCII_LEN; i++) {
        printf(" ");
    }

    printf("] %.2f%%\n", cpu_usage);
}

int main() {
    signal(SIGINT, handle_signal);

    double cpu_usage;

    while (1) {
        FILE *htop = popen(HTOP_CMD, "r");

        if (htop == NULL) {
            perror("Error opening htop");
            exit(1);
        }

        char line[1024];

        while (fgets(line, sizeof(line), htop)) {
            if (strstr(line, "CPU: ")) {
                char *cpu_usage_str = strchr(line, ':') + 2;
                double temp = atof(cpu_usage_str);
                cpu_usage = temp;
            }
        }

        pclose(htop);

        draw_cpu_bar(cpu_usage);

        sleep(1);
    }

    return 0;
}