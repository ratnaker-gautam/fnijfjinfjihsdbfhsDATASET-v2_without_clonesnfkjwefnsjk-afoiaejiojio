//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

typedef struct job {
    int profit;
    int deadline;
} job;

int compare(const void *a, const void *b) {
    job *j1 = (job *)a;
    job *j2 = (job *)b;
    return j2->profit - j1->profit;
}

int jobScheduling(job jobs[], int n) {
    qsort(jobs, n, sizeof(job), compare);

    int max_deadline = 0;
    for (int i = 0; i < n; i++) {
        if (jobs[i].deadline > max_deadline) {
            max_deadline = jobs[i].deadline;
        }
    }

    int profit[max_deadline];
    for (int i = 0; i < max_deadline; i++) {
        profit[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        int j = jobs[i].deadline - 1;
        while (j >= 0 && profit[j] != 0) {
            j--;
        }
        if (j >= 0) {
            profit[j] = jobs[i].profit;
        }
    }

    int total_profit = 0;
    for (int i = 0; i < max_deadline; i++) {
        total_profit += profit[i];
    }

    return total_profit;
}

int main() {
    job jobs[] = {
        {20, 2},
        {15, 2},
        {10, 1},
        {5, 3},
        {1, 4},
    };
    int n = sizeof(jobs) / sizeof(jobs[0]);

    printf("Total profit: %d\n", jobScheduling(jobs, n));

    return 0;
}