//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/sysinfo.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>

#define MAX_CPUS 128
#define CPU_INFO_FILE "/proc/stat"
#define SAMPLE_INTERVAL 1 // in seconds
#define ALERT_THRESHOLD 80 // percentage

volatile sig_atomic_t stop_monitoring = 0;

void handle_sigint(int sig) {
    stop_monitoring = 1;
}

typedef struct {
    int cpu_id;
    unsigned long long prev_total;
    unsigned long long prev_idle;
} cpu_usage_t;

void* monitor_cpu_usage(void* arg) {
    cpu_usage_t* cpu = (cpu_usage_t*)arg;
    FILE* fp;
    char buffer[256];
    unsigned long long total, idle;

    while (!stop_monitoring) {
        fp = fopen(CPU_INFO_FILE, "r");
        if (!fp) {
            perror("Failed to open /proc/stat");
            return NULL;
        }

        int cpu_index = 0;
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            if (strncmp(buffer, "cpu", 3) == 0 && cpu_index == cpu->cpu_id) {
                unsigned long long user, nice, system, irq, soft_irq, steal, guest, guest_nice;
                sscanf(buffer, "cpu%d %llu %llu %llu %llu %llu %llu %llu %llu", 
                       &cpu_index, &user, &nice, &system, &irq, 
                       &soft_irq, &steal, &guest, &guest_nice);

                total = user + nice + system + irq + soft_irq + steal + guest + guest_nice;
                idle = idle + nice;

                unsigned long long total_delta = total - cpu->prev_total;
                unsigned long long idle_delta = idle - cpu->prev_idle;

                if (total_delta > 0) {
                    float cpu_usage = 100.0 * (1.0 - (float)idle_delta / (float)total_delta);
                    printf("CPU %d Usage: %.2f%%\n", cpu->cpu_id, cpu_usage);

                    if (cpu_usage > ALERT_THRESHOLD) {
                        printf("Warning: CPU %d usage exceeded threshold! Current usage: %.2f%%\n", cpu->cpu_id, cpu_usage);
                    }

                    cpu->prev_total = total;
                    cpu->prev_idle = idle;
                }
                break;
            }
            cpu_index++;
        }

        fclose(fp);
        sleep(SAMPLE_INTERVAL);
    }
    return NULL;
}

int main() {
    signal(SIGINT, handle_sigint);

    int num_cpus = sysconf(_SC_NPROCESSORS_ONLN);
    if(num_cpus < 1 || num_cpus > MAX_CPUS) {
        fprintf(stderr, "Invalid number of CPUs: %d\n", num_cpus);
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_CPUS];
    cpu_usage_t cpu_data[MAX_CPUS];

    for (int i = 0; i < num_cpus; i++) {
        cpu_data[i].cpu_id = i;
        cpu_data[i].prev_total = 0;
        cpu_data[i].prev_idle = 0;
        pthread_create(&threads[i], NULL, monitor_cpu_usage, (void*)&cpu_data[i]);
    }

    for (int i = 0; i < num_cpus; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("CPU usage monitoring terminated.\n");
    return EXIT_SUCCESS;
}