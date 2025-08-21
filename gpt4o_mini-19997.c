//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <wait.h>

#define JOBS_COUNT 10
#define MAX_DEADLINE 5

typedef struct {
    int jobId;
    int profit;
    int deadline;
} Job;

void sortJobsByProfit(Job jobs[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (jobs[j].profit < jobs[j + 1].profit) {
                Job temp = jobs[j];
                jobs[j] = jobs[j + 1];
                jobs[j + 1] = temp;
            }
        }
    }
}

void pickJobs(Job jobs[], int n) {
    int result[MAX_DEADLINE];
    int slot[MAX_DEADLINE];

    for (int i = 0; i < MAX_DEADLINE; i++) {
        slot[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = (jobs[i].deadline < MAX_DEADLINE ? jobs[i].deadline : MAX_DEADLINE) - 1; j >= 0; j--) {
            if (slot[j] == -1) {
                slot[j] = i;
                break;
            }
        }
    }

    printf("Jobs selected by process %d:\n", getpid());
    int totalProfit = 0;
    for (int i = 0; i < MAX_DEADLINE; i++) {
        if (slot[i] != -1) {
            printf("Job ID: %d with Profit: %d\n", jobs[slot[i]].jobId, jobs[slot[i]].profit);
            totalProfit += jobs[slot[i]].profit;
        }
    }
    printf("Total Profit from selected jobs: %d\n\n", totalProfit);
}

int main() {
    Job jobs[JOBS_COUNT] = {
        {1, 100, 2},
        {2, 19, 1},
        {3, 27, 2},
        {4, 25, 1},
        {5, 15, 3},
        {6, 30, 1},
        {7, 10, 2},
        {8, 50, 3},
        {9, 60, 1},
        {10, 40, 3}
    };

    sortJobsByProfit(jobs, JOBS_COUNT);
    
    pid_t pids[JOBS_COUNT];
    for (int i = 0; i < JOBS_COUNT; i++) {
        if ((pids[i] = fork()) < 0) {
            perror("Fork failed");
            exit(1);
        }
        if (pids[i] == 0) {
            // Child process
            pickJobs(jobs, JOBS_COUNT);
            exit(0);
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < JOBS_COUNT; i++) {
        wait(NULL);
    }

    printf("All processes completed.\n");
    return 0;
}