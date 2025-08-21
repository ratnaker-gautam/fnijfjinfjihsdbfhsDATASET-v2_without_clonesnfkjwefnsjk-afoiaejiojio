//Code Llama-13B DATASET v1.0 Category: Greedy Algorithms ; Style: portable
/*
 * A unique C Greedy Algorithms example program in a portable style
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 100
#define MAX_JOBS 1000

typedef struct {
    int start_time;
    int end_time;
    int profit;
} Job;

int compare_jobs(const void *a, const void *b) {
    Job *job_a = (Job *) a;
    Job *job_b = (Job *) b;

    if (job_a->profit > job_b->profit) {
        return -1;
    } else if (job_a->profit < job_b->profit) {
        return 1;
    } else {
        return 0;
    }
}

void sort_jobs(Job *jobs, int num_jobs) {
    qsort(jobs, num_jobs, sizeof(Job), compare_jobs);
}

int schedule_jobs(Job *jobs, int num_jobs) {
    int total_profit = 0;
    int i;

    sort_jobs(jobs, num_jobs);

    for (i = 0; i < num_jobs; i++) {
        Job *job = &jobs[i];

        if (job->start_time >= job->end_time) {
            continue;
        }

        total_profit += job->profit;
    }

    return total_profit;
}

int main(void) {
    Job jobs[MAX_JOBS] = {
        {1, 2, 100},
        {3, 5, 200},
        {1, 1, 50},
        {2, 3, 150},
        {3, 4, 300},
    };

    int num_jobs = sizeof(jobs) / sizeof(Job);

    int total_profit = schedule_jobs(jobs, num_jobs);

    printf("Total profit: %d\n", total_profit);

    return 0;
}