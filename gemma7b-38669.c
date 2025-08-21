//Gemma-7B DATASET v1.0 Category: Task Scheduler ; Style: beginner-friendly
#include <stdio.h>
#include <time.h>

#define NUM_TASKS 5

typedef struct task
{
    char name[20];
    int priority;
    void (*func)(void);
} task_t;

void task_one(void)
{
    printf("Task one is running!\n");
}

void task_two(void)
{
    printf("Task two is running!\n");
}

void task_three(void)
{
    printf("Task three is running!\n");
}

void task_four(void)
{
    printf("Task four is running!\n");
}

void task_five(void)
{
    printf("Task five is running!\n");
}

void scheduler(task_t tasks[], int num_tasks)
{
    int i;
    time_t now = time(NULL);
    for (i = 0; i < num_tasks; i++)
    {
        if (tasks[i].priority > now)
        {
            printf("Task %s is scheduled to run at %ld.\n", tasks[i].name, tasks[i].priority);
        }
    }
}

int main()
{
    task_t tasks[NUM_TASKS] =
    {
        {"Task one", 10, task_one},
        {"Task two", 8, task_two},
        {"Task three", 6, task_three},
        {"Task four", 4, task_four},
        {"Task five", 2, task_five}
    };

    scheduler(tasks, NUM_TASKS);

    return 0;
}