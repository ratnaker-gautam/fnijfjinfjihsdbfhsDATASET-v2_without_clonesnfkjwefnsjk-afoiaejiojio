//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: invasive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX 100
#define DELAY 2

//process structure
struct process
{
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

//function to execute the process
void execute_process(struct process* proc, int quantum)
{
    printf("\nProcess %d is executed", proc->pid);
    proc->burst_time -= quantum;
    if(proc->burst_time > 0)
    {
        printf("\nProcess %d is suspended", proc->pid);
    }
    else
    {
        printf("\nProcess %d is terminated", proc->pid);
    }
}

//function to schedule the process
void schedule_process(struct process* proc_arr, int n, int quantum)
{
    int i, j, max_bt = 0, max_index = 0;
    for(i = 0; i < n; i++)
    {
        if(proc_arr[i].burst_time > max_bt)
        {
            max_bt = proc_arr[i].burst_time;
            max_index = i;
        }
    }
    for(i = 0; i < n; i++)
    {
        if(i == max_index)
        {
            continue;
        }
        for(j = 0; j < max_bt/quantum && i < n - 1; j++)
        {
            execute_process(&proc_arr[i], quantum);
            i++;
        }
        if(i < n - 1)
        {
            execute_process(&proc_arr[i], proc_arr[i].burst_time);
        }
    }
    execute_process(&proc_arr[max_index], max_bt);
}

//main function
int main()
{
    int n, i, quantum, max_bt = 0, sum_wt = 0, sum_tt = 0;
    struct process proc_arr[MAX];

    //initialize the process
    for(i = 0; i < MAX; i++)
    {
        proc_arr[i].pid = i + 1;
        proc_arr[i].burst_time = rand() % 51 + 1;
    }

    //get the number of processes
    printf("\nEnter the number of processes: ");
    scanf("%d", &n);

    //get the time quantum
    printf("\nEnter the time quantum: ");
    scanf("%d", &quantum);

    //calculate the maximum burst time
    for(i = 0; i < n; i++)
    {
        if(proc_arr[i].burst_time > max_bt)
        {
            max_bt = proc_arr[i].burst_time;
        }
    }

    //execute the process
    for(i = 0; i < n; i++)
    {
        printf("\nProcess %d is arrived", proc_arr[i].pid);
        proc_arr[i].waiting_time = 0;
        proc_arr[i].turnaround_time = 0;
    }
    schedule_process(proc_arr, n, quantum);

    //calculate the average waiting time and turnaround time
    for(i = 0; i < n; i++)
    {
        sum_wt += proc_arr[i].waiting_time;
        sum_tt += proc_arr[i].turnaround_time;
    }
    printf("\nAverage waiting time: %.2f", (float)sum_wt/n);
    printf("\nAverage turnaround time: %.2f", (float)sum_tt/n);

    return 0;
}