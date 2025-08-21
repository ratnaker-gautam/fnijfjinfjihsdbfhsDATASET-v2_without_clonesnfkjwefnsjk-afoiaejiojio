//Gemma-7B DATASET v1.0 Category: Task Scheduler ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SCHEDULE_SIZE 10

typedef struct Task {
    char name[20];
    int priority;
    int start_time;
    int end_time;
} Task;

Task tasks[MAX_SCHEDULE_SIZE];

void schedule_add(char *name, int priority, int start_time, int end_time)
{
    for (int i = 0; i < MAX_SCHEDULE_SIZE; i++)
    {
        if (tasks[i].name[0] == '\0')
        {
            strcpy(tasks[i].name, name);
            tasks[i].priority = priority;
            tasks[i].start_time = start_time;
            tasks[i].end_time = end_time;
            return;
        }
    }

    printf("Error: schedule is full!\n");
}

void schedule_print()
{
    for (int i = 0; i < MAX_SCHEDULE_SIZE; i++)
    {
        if (tasks[i].name[0] != '\0')
        {
            printf("Name: %s, Priority: %d, Start Time: %d, End Time: %d\n", tasks[i].name, tasks[i].priority, tasks[i].start_time, tasks[i].end_time);
        }
    }
}

int main()
{
    schedule_add("Task 1", 1, 9, 12);
    schedule_add("Task 2", 2, 10, 13);
    schedule_add("Task 3", 3, 11, 14);
    schedule_print();

    return 0;
}