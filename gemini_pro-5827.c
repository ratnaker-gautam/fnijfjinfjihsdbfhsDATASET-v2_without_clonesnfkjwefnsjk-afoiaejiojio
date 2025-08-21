//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_JOBS 10
#define MAX_NAME 32
#define MAX_CMD 128

struct job {
    char name[MAX_NAME];
    char cmd[MAX_CMD];
    time_t time;
};

struct job_queue {
    struct job jobs[MAX_JOBS];
    int head;
    int tail;
};

void init_queue(struct job_queue *queue)
{
    queue->head = 0;
    queue->tail = 0;
}

int is_empty(struct job_queue *queue)
{
    return queue->head == queue->tail;
}

int is_full(struct job_queue *queue)
{
    return (queue->tail + 1) % MAX_JOBS == queue->head;
}

int enqueue(struct job_queue *queue, struct job *job)
{
    if (is_full(queue)) {
        return -1;
    }
    queue->jobs[queue->tail] = *job;
    queue->tail = (queue->tail + 1) % MAX_JOBS;
    return 0;
}

int dequeue(struct job_queue *queue, struct job *job)
{
    if (is_empty(queue)) {
        return -1;
    }
    *job = queue->jobs[queue->head];
    queue->head = (queue->head + 1) % MAX_JOBS;
    return 0;
}

int main()
{
    struct job_queue queue;
    struct job job;
    char buf[1024];
    time_t now = time(NULL);

    init_queue(&queue);

    while (1) {
        printf("Enter a job name: ");
        fgets(buf, sizeof(buf), stdin);
        if (buf[0] == '\n') {
            break;
        }
        strncpy(job.name, buf, MAX_NAME - 1);
        job.name[MAX_NAME - 1] = '\0';

        printf("Enter a command to run: ");
        fgets(buf, sizeof(buf), stdin);
        strncpy(job.cmd, buf, MAX_CMD - 1);
        job.cmd[MAX_CMD - 1] = '\0';

        job.time = now + 60;

        if (enqueue(&queue, &job) < 0) {
            printf("Error: Queue is full!\n");
        }
    }

    while (!is_empty(&queue)) {
        if (dequeue(&queue, &job) < 0) {
            printf("Error: Queue is empty!\n");
        }

        printf("Running job '%s' at %s\n", job.name, ctime(&job.time));

        if (system(job.cmd) < 0) {
            printf("Error: Failed to run command '%s'!\n", job.cmd);
        }
    }

    return 0;
}