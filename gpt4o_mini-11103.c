//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <time.h>

#define MAX_CPUS 16
#define TITLE "💻 Cyberpunk CPU Monitor 💻"
#define LINE_WIDTH 70

void draw_line(char c) {
    for (int i = 0; i < LINE_WIDTH; i++) {
        putchar(c);
    }
    putchar('\n');
}

void draw_title() {
    draw_line('~');
    printf("%*s\n", (LINE_WIDTH + strlen(TITLE)) / 2, TITLE);
    draw_line('~');
}

void display_cpu_usage(double percentage[], int num_cpus) {
    for (int i = 0; i < num_cpus; i++) {
        printf("CPU %d: [", i);
        int bars = (int)(percentage[i] / 100 * 50);  // Scale to 50 characters
        for (int j = 0; j < 50; j++) {
            if (j < bars) {
                printf("█");
            } else {
                printf(" ");
            }
        }
        printf("] %.2f%%\n", percentage[i]);
    }
}

void get_cpu_usage(double percentage[], int num_cpus) {
    FILE *fp;
    char line[256];
    long unsigned int user_time, nice_time, system_time, idle_time, iowait_time, irq_time, softirq_time, total_time;
    
    fp = fopen("/proc/stat", "r");
    if (!fp) {
        perror("Failed to open /proc/stat");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_cpus; i++) {
        fgets(line, sizeof(line), fp);
        if (sscanf(line, "cpu%d %lu %lu %lu %lu %lu %lu %lu", &i, &user_time, &nice_time, &system_time, 
                   &idle_time, &iowait_time, &irq_time, &softirq_time) == 8) {
            total_time = user_time + nice_time + system_time + idle_time + iowait_time + irq_time + softirq_time;
            percentage[i] = (double)(total_time - idle_time) / total_time * 100;
        }
    }

    fclose(fp);
}

int main() {
    int num_cpus = sysconf(_SC_NPROCESSORS_ONLN);
    if (num_cpus > MAX_CPUS) num_cpus = MAX_CPUS; // Limit to MAX_CPUS
    
    double cpu_usage[MAX_CPUS] = {0};
    time_t last_check = time(NULL);

    draw_title();

    while (1) {
        if (difftime(time(NULL), last_check) >= 1.0) {
            get_cpu_usage(cpu_usage, num_cpus);
            last_check = time(NULL);
            printf("\033[H\033[J"); // Clear screen

            draw_title();
            display_cpu_usage(cpu_usage, num_cpus);
            draw_line('~');
        }
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}