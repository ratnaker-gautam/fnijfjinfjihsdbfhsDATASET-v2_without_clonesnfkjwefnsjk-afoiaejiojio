//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_JOBS 10
#define MAX_PRIORITY 20

typedef struct {
    int pid;
    int priority;
    char command[80];
} Job;

Job jobs[MAX_JOBS];
int num_jobs = 0;

void add_job(char *command, int priority) {
    if (num_jobs >= MAX_JOBS) {
        printf("Error: Too many jobs.\n");
        return;
    }

    int i;
    for (i = 0; i < num_jobs; i++) {
        if (jobs[i].priority > priority) {
            memmove(&jobs[i + 1], &jobs[i], sizeof(Job) * (num_jobs - i));
            break;
        }
    }

    jobs[i] = (Job) {
       .pid = 0,
       .priority = priority,
       .command = command
    };

    num_jobs++;
}

void run_job(int index) {
    if (index >= num_jobs) {
        return;
    }

    Job *job = &jobs[index];

    int pid = fork();
    if (pid == 0) {
        execlp(job->command, job->command, NULL);
        exit(1);
    } else if (pid == -1) {
        printf("Error: Failed to fork.\n");
    } else {
        int status;
        waitpid(pid, &status, 0);
        printf("Job %d completed.\n", index);
    }
}

void schedule_jobs() {
    while (num_jobs > 0) {
        int highest_priority = 0;
        int highest_index = 0;

        for (int i = 0; i < num_jobs; i++) {
            if (jobs[i].priority > highest_priority) {
                highest_priority = jobs[i].priority;
                highest_index = i;
            }
        }

        run_job(highest_index);
    }
}

int main() {
    add_job("ls", 10);
    add_job("sleep 5", 5);
    add_job("echo Hello, world!", 15);

    schedule_jobs();

    return 0;
}