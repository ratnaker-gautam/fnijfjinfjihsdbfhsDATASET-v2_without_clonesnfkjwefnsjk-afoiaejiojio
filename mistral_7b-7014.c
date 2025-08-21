//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PROC 5
#define QLEN 5
#define TIME_QUANTUM 10
#define INFTY 100000

typedef struct {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

Process proc[MAX_PROC];
int pcount = 0;
int q[QLEN];
int qfront = 0;
int qrear = -1;

void scheduler() {
    int i, j, time = 0;
    while (pcount > 0 || qfront < qrear) {
        if (pcount > 0) {
            for (i = 0; i < pcount; i++) {
                if (proc[i].burst_time > 0) {
                    proc[i].burst_time--;
                    time++;
                    proc[i].waiting_time += time;
                    if (proc[i].burst_time == 0) {
                        pcount--;
                        printf("\nProcess %d completed in %d units of time\n", proc[i].pid, proc[i].waiting_time + proc[i].burst_time);
                        break;
                    }
                }
            }
        } else {
            if (qfront == qrear) {
                time++;
                continue;
            }
            int pid = q[qfront++];
            Process *p = &proc[pcount++];
            p->pid = pid;
            p->burst_time = TIME_QUANTUM;
            p->waiting_time = 0;
            p->turnaround_time = 0;
            time += TIME_QUANTUM;
        }
    }
}

void create_process(int pid, int burst_time) {
    if (pcount < MAX_PROC) {
        proc[pcount++] = (Process){pid, burst_time, 0, 0};
    } else {
        if (qrear < QLEN) {
            q[++qrear] = pid;
        }
    }
}

int main() {
    int i;
    create_process(1, 3);
    create_process(2, 6);
    create_process(3, 2);
    create_process(4, 5);
    create_process(5, 7);

    if (qrear >= 0) {
        for (i = 0; i < qrear + 1; i++) {
            create_process(q[i], TIME_QUANTUM);
        }
    }

    scheduler();

    return 0;
}