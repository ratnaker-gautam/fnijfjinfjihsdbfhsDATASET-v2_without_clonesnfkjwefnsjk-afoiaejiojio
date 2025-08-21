//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: sophisticated
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <sched.h>
#include <stdio.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>

#define KIB(x) (x << 10)
#define MIB(x) (x << 20)

int main() {
    pid_t pid;
    int status;

    int affinity[128];
    for (int i = 0; i < 128; i++)
        affinity[i] = i;

    const char *pin_cmd = "taskset -p %s %u";
    const char *numa_mem_cmd = "numactl --interleave=all numastat -c -m";
    const char *run_cmd = "fio --name=opt_fio --rw=randwrite --bs=256k "
                           "--size=1g --runtime=60 --direct=0";

    // Initialize Linux kernel memory allocation algorithm
    system("echo 1 > /proc/sys/vm/zone_reclaim_mode");
    system("echo 6 > /proc/sys/vm/lowmem_reserve_ratio");

    // Create child process
    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (!pid) {
        // Child process

        // Set CPU affinity
        sched_setaffinity(getpid(), sizeof(affinity), (cpu_set_t *)affinity);

        // Interleave memory allocation across NUMA nodes
        system(numa_mem_cmd);

        // Run benchmark
        system(run_cmd);

        return 0;
    } else {
        // Parent process

        // Set CPU affinity
        sched_setaffinity(getpid(), sizeof(affinity), (cpu_set_t *)affinity);

        // Pin child process to a specific CPU
        char cmd[sizeof(pin_cmd) + 10];
        snprintf(cmd, sizeof(cmd), pin_cmd, "%d", pid, 0);
        system(cmd);

        // Wait for child process to finish
        waitpid(pid, &status, 0);

        if (status != 0) {
            printf("Child process exited with error %d\n", status);
            return 1;
        }
    }

    return 0;
}