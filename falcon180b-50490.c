//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 10

struct task {
    char name[20];
    int priority;
    int duration;
    int start_time;
    int end_time;
};

void add_task(struct task *tasks, int index, char *name, int priority, int duration) {
    strcpy(tasks[index].name, name);
    tasks[index].priority = priority;
    tasks[index].duration = duration;
    tasks[index].start_time = 0;
    tasks[index].end_time = 0;
}

void print_tasks(struct task *tasks, int num_tasks) {
    printf("Tasks:\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%s (%d) - Duration: %d\n", tasks[i].name, tasks[i].priority, tasks[i].duration);
    }
}

int find_empty_slot(struct task *tasks, int num_tasks) {
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].start_time == 0 && tasks[i].end_time == 0) {
            return i;
        }
    }
    return -1;
}

void schedule_tasks(struct task *tasks, int num_tasks) {
    int current_time = 0;
    while (current_time < 1000) {
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].start_time == current_time && tasks[i].end_time == 0) {
                tasks[i].end_time = current_time + tasks[i].duration;
            }
            if (tasks[i].start_time == current_time && tasks[i].end_time!= 0) {
                tasks[i].end_time = 0;
            }
        }
        current_time++;
    }
}

int main() {
    struct task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, num_tasks++, "Romeo's Arrival", 1, 10);
    add_task(tasks, num_tasks++, "Juliet's Awakening", 2, 20);
    add_task(tasks, num_tasks++, "The Balcony Scene", 3, 30);
    add_task(tasks, num_tasks++, "Tybalt's Death", 4, 15);
    add_task(tasks, num_tasks++, "The Wedding", 5, 50);
    add_task(tasks, num_tasks++, "The Poison", 6, 10);
    add_task(tasks, num_tasks++, "The Duel", 7, 20);
    add_task(tasks, num_tasks++, "The Tomb", 8, 30);
    add_task(tasks, num_tasks++, "The End", 9, 10);

    print_tasks(tasks, num_tasks);

    schedule_tasks(tasks, num_tasks);

    printf("\nSchedule:\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%s - Start: %d, End: %d\n", tasks[i].name, tasks[i].start_time, tasks[i].end_time);
    }

    return 0;
}