//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void task_romeo(void);
void task_juliet(void);

int main(void) {
    struct tm schedule[3] = {
        {0, 0, 0, 0, 0, 0, 0, 0, -1},
        {0, 0, 5, 0, 0, 0, 0, 0, -1},
        {0, 0, 10, 0, 0, 0, 0, 0, -1}
    };
    int i = 0;

    // Initialize srand with current time
    srand(time(NULL));

    // Set random delays for tasks
    for (i = 0; i < 3; i++) {
        schedule[i].tm_sec += rand() % 6;
    }

    // Print schedule
    printf("Schedule:\n");
    for (i = 0; i < 3; i++) {
        printf("%02d:%02d:%02d - %s\n",
            schedule[i].tm_hour,
            schedule[i].tm_min,
            schedule[i].tm_sec,
            (i == 0)? "Romeo" : (i == 1)? "Juliet" : "Both"
        );
    }

    // Execute tasks
    while (1) {
        for (i = 0; i < 3; i++) {
            if (schedule[i].tm_sec == 0) {
                if (i == 0) {
                    task_romeo();
                } else if (i == 1) {
                    task_juliet();
                } else {
                    task_romeo();
                    task_juliet();
                }
            }
        }
        // Wait for next task
        sleep(1);
    }

    return 0;
}

void task_romeo(void) {
    printf("Romeo: Wherefore art thou, Juliet?\n");
}

void task_juliet(void) {
    printf("Juliet: My Romeo, I am here!\n");
}