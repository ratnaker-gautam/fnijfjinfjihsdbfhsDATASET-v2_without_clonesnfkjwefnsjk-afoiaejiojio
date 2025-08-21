//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ephemeral
#define MAX_PROC 5
#define Q_LEN 5
#define TIME_QUANTUM 2

typedef struct {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} process;

process processes[MAX_PROC];
int front = 0, rear = -1;

void add_process(int pid, int burst_time) {
    if ((rear + 1) % MAX_PROC == front) {
        printf("Queue is Full!\n");
        return;
    }

    processes[++rear].pid = pid;
    processes[rear].burst_time = burst_time;
}

void round_robin() {
    int time = 0, count = 0, i = front;

    while (front != rear || count < MAX_PROC) {
        process *p = &processes[i];

        if (p->burst_time > 0) {
            if (p->burst_time <= TIME_QUANTUM) {
                time += p->burst_time;
                p->burst_time = 0;
                p->waiting_time = time - p->burst_time;
                p->turnaround_time = time + p->waiting_time;
                i = (i + 1) % MAX_PROC;
                count++;
            } else {
                time += TIME_QUANTUM;
                p->burst_time -= TIME_QUANTUM;
                i = (i + 1) % MAX_PROC;
            }
        } else {
            i = (i + 1) % MAX_PROC;
            count++;
        }
    }

    printf("\nProcess ID\tWaiting Time\tTurnaround Time\n");
    for (int j = front; j <= rear; j = (j + 1) % MAX_PROC) {
        process *p = &processes[j];
        printf("%d\t%d\t%d\n", p->pid, p->waiting_time, p->turnaround_time);
    }
}

int main() {
    add_process(1, 10);
    add_process(2, 3);
    add_process(3, 7);
    add_process(4, 5);
    add_process(5, 1);

    round_robin();

    return 0;
}