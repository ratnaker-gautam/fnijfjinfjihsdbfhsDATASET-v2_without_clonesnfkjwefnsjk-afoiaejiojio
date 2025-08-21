//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Claude Shannon
// Scheduler in Claude Shannon style

// Process structure
typedef struct {
    int pid;            // Process ID
    int arrival_time;   // Arrival time
    int burst_time;     // Burst time
    int priority;       // Priority
    int waiting_time;  // Waiting time
    int turnaround_time;// Turnaround time
    int completion_time;// Completion time
} Process;

// Function to find waiting time of all processes
void find_waiting_time(Process processes[], int n) {
    // Initialize waiting time of all processes to 0
    for (int i = 0; i < n; i++) {
        processes[i].waiting_time = 0;
    }

    // Calculate waiting time for each process
    for (int i = 1; i < n; i++) {
        processes[i].waiting_time = processes[i-1].waiting_time + processes[i-1].burst_time;
    }
}

// Function to find turnaround time of all processes
void find_turnaround_time(Process processes[], int n) {
    // Calculate turnaround time for each process
    for (int i = 0; i < n; i++) {
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
    }
}

// Function to find average waiting time and average turnaround time
void find_average_times(Process processes[], int n) {
    // Initialize average waiting time and average turnaround time to 0
    float average_waiting_time = 0;
    float average_turnaround_time = 0;

    // Calculate average waiting time and average turnaround time
    for (int i = 0; i < n; i++) {
        average_waiting_time += processes[i].waiting_time;
        average_turnaround_time += processes[i].turnaround_time;
    }

    average_waiting_time /= n;
    average_turnaround_time /= n;

    // Print average waiting time and average turnaround time
    printf("Average waiting time: %.2f\n", average_waiting_time);
    printf("Average turnaround time: %.2f\n", average_turnaround_time);
}

// Main function
int main() {
    // Create an array of processes
    Process processes[] = {
        {1, 0, 5, 1},
        {2, 1, 4, 2},
        {3, 2, 3, 3},
        {4, 3, 2, 4},
        {5, 4, 1, 5}
    };

    // Find waiting time for all processes
    find_waiting_time(processes, 5);

    // Find turnaround time for all processes
    find_turnaround_time(processes, 5);

    // Find average waiting time and average turnaround time
    find_average_times(processes, 5);

    return 0;
}