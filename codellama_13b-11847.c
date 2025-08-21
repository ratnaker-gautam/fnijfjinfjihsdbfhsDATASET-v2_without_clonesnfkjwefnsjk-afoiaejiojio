//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: puzzling
int main() {
    int i, j, k;
    int n = 5;
    int processes[n][2];
    int completion_time[n];
    int waiting_time[n];
    int turnaround_time[n];
    int average_waiting_time;
    int average_turnaround_time;

    // Initialize processes
    for (i = 0; i < n; i++) {
        processes[i][0] = i;
        processes[i][1] = rand() % 10 + 1;
    }

    // Sort processes by burst time
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (processes[i][1] > processes[j][1]) {
                int temp = processes[i][0];
                processes[i][0] = processes[j][0];
                processes[j][0] = temp;
            }
        }
    }

    // Schedule processes
    int current_time = 0;
    for (i = 0; i < n; i++) {
        current_time += processes[i][1];
        completion_time[i] = current_time;
        waiting_time[i] = current_time - processes[i][1];
        turnaround_time[i] = completion_time[i] - processes[i][0];
    }

    // Calculate average waiting time and turnaround time
    average_waiting_time = 0;
    average_turnaround_time = 0;
    for (i = 0; i < n; i++) {
        average_waiting_time += waiting_time[i];
        average_turnaround_time += turnaround_time[i];
    }
    average_waiting_time /= n;
    average_turnaround_time /= n;

    // Print results
    printf("Processes\tBurst Time\tCompletion Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i][0], processes[i][1], completion_time[i], waiting_time[i], turnaround_time[i]);
    }
    printf("Average Waiting Time: %d\n", average_waiting_time);
    printf("Average Turnaround Time: %d\n", average_turnaround_time);

    return 0;
}