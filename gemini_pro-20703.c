//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

// A task structure
typedef struct task {
    int id;             // Task ID
    int arrival_time;   // Arrival time
    int burst_time;     // Burst time
    int priority;       // Priority
    int remaining_time; // Remaining time
    int start_time;     // Start time
    int finish_time;    // Finish time
    int turnaround_time;// Turnaround time
    int waiting_time;   // Waiting time
} task;

// A comparison function for tasks
int compare_tasks(const void *a, const void *b) {
    const task *task1 = a;
    const task *task2 = b;

    // Sort by arrival time first
    if (task1->arrival_time != task2->arrival_time) {
        return task1->arrival_time - task2->arrival_time;
    }

    // Then sort by priority
    return task2->priority - task1->priority; // Descending order
}

// A function to schedule tasks using the Shortest Job First (SJF) algorithm
void schedule_sjf(task *tasks, int num_tasks) {
    // Sort the tasks
    qsort(tasks, num_tasks, sizeof(task), compare_tasks);
    
    printf("SJF Scheduling Algorithm:\n");
    printf("-------------------------\n");
    printf("Task ID\tArrival Time\tBurst Time\tPriority\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\n", tasks[i].id, tasks[i].arrival_time, tasks[i].burst_time, tasks[i].priority);
    }
    printf("\n");

    // Initialize the current time to 0
    int current_time = 0;

    // Initialize the finished tasks counter to 0
    int finished_tasks = 0;

    // Loop until all tasks are finished
    while (finished_tasks < num_tasks) {
        // Find the next task to execute
        int next_task = -1;
        for (int i = 0; i < num_tasks; i++) {
            // Check if the task has arrived and is not finished
            if (tasks[i].arrival_time <= current_time && tasks[i].remaining_time > 0) {
                // If this is the first task, or if this task has a shorter remaining time, set it as the next task
                if (next_task == -1 || tasks[i].remaining_time < tasks[next_task].remaining_time) {
                    next_task = i;
                }
            }
        }

        // If no task can be executed, increment the current time
        if (next_task == -1) {
            current_time++;
            continue;
        }

        // Execute the task
        tasks[next_task].remaining_time--;
        current_time++;

        // If the task is finished, update its finish time and calculate its turnaround time and waiting time
        if (tasks[next_task].remaining_time == 0) {
            tasks[next_task].finish_time = current_time;
            tasks[next_task].turnaround_time = tasks[next_task].finish_time - tasks[next_task].arrival_time;
            tasks[next_task].waiting_time = tasks[next_task].turnaround_time - tasks[next_task].burst_time;
            finished_tasks++;
        }
    }

    // Print the results
    printf("Task ID\tArrival Time\tBurst Time\tPriority\tStart Time\tFinish Time\tTurnaround Time\tWaiting Time\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", tasks[i].id, tasks[i].arrival_time, tasks[i].burst_time, tasks[i].priority, tasks[i].start_time, tasks[i].finish_time, tasks[i].turnaround_time, tasks[i].waiting_time);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));
    
    // Initialize the task array with a random number of tasks
    int num_tasks = 5;
    task tasks[num_tasks];
    
    // Initialize the task array with random values
    for (int i = 0; i < num_tasks; i++) {
        tasks[i].id = i + 1;
        tasks[i].arrival_time = rand() % 10;
        tasks[i].burst_time = rand() % 10 + 1;
        tasks[i].priority = rand() % 10 + 1;
        tasks[i].remaining_time = tasks[i].burst_time;
    }

    // Schedule the tasks using the SJF algorithm
    schedule_sjf(tasks, num_tasks);
    
    return 0;
}