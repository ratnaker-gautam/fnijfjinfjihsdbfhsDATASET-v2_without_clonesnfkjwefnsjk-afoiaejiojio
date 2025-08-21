//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: shocked
// C Task Scheduler: The Ultimate Shocker!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Unbelievable Task Structure, Never Before Seen!
typedef struct Task {
    char* name;     // Task's grand designation
    int priority;    // Task's weight in the scheduling ring
    unsigned long delay; // Time until the task goes bananas
    void (*function)(); // The task's thrilling execution plan
} Task;

// The Arena of Tasks, Where Champions Clash!
#define MAX_TASKS 10
Task tasks[MAX_TASKS];

// The Grand Task Scheduler, Master of Time!
void* taskScheduler(void* arg) {
    // Grab the next task, fresh from the ring!
    Task* task = (Task*)arg;

    // Countdown to task execution, the suspense is killing me!
    sleep(task->delay);

    // Execute the task, unleashing its fury!
    task->function();

    // Task completed, victorious or defeated!
    printf("Task '%s' completed!\n", task->name);
    return NULL;
}

// Task 1: "Hello World" - The Timeless Classic!
void task1() {
    printf("Hello World!\n");
}

// Task 2: "Fibonacci Frenzy" - The Mathematical Extravaganza!
void task2() {
    int n1 = 0, n2 = 1, next;
    printf("Fibonacci series: 0, 1");
    for (int i = 2; i < 10; i++) {
        next = n1 + n2;
        printf(", %d", next);
        n1 = n2;
        n2 = next;
    }
    printf("\n");
}

// Task 3: "Pi Approximation" - The Cosmic Conundrum!
void task3() {
    double pi = 3.14159265358979323846;
    printf("Pi approximation: %.15f\n", pi);
}

// Task 4: "Sorting Surprise" - The Algorithmic Showdown!
void task4() {
    int numbers[] = {9, 2, 7, 4, 5, 6, 1, 8, 3};
    int size = sizeof(numbers) / sizeof(int);
    
    // Bubble sort, the ol' reliable!
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (numbers[j] > numbers[j + 1]) {
                int temp = numbers[j];
                numbers[j] = numbers[j + 1];
                numbers[j + 1] = temp;
            }
        }
    }

    printf("Sorted array:");
    for (int i = 0; i < size; i++) {
        printf(" %d", numbers[i]);
    }
    printf("\n");
}

// Task 5: "Time Traveler" - The Quantum Leap!
void task5() {
    time_t current_time;
    struct tm *time_info;

    time(&current_time);
    time_info = localtime(&current_time);

    printf("Current time: %s", asctime(time_info));
}

int main() {
    // Brace yourself for the most epic task creation ever!
    strcpy(tasks[0].name, "Hello World");
    tasks[0].priority = 1;
    tasks[0].delay = 1;
    tasks[0].function = task1;

    strcpy(tasks[1].name, "Fibonacci Frenzy");
    tasks[1].priority = 2;
    tasks[1].delay = 5;
    tasks[1].function = task2;

    strcpy(tasks[2].name, "Pi Approximation");
    tasks[2].priority = 3;
    tasks[2].delay = 10;
    tasks[2].function = task3;

    strcpy(tasks[3].name, "Sorting Surprise");
    tasks[3].priority = 4;
    tasks[3].delay = 15;
    tasks[3].function = task4;

    strcpy(tasks[4].name, "Time Traveler");
    tasks[4].priority = 5;
    tasks[4].delay = 20;
    tasks[4].function = task5;

    // Prepare for takeoff, my friend!
    pthread_t threads[MAX_TASKS];

    for (int i = 0; i < MAX_TASKS; i++) {
        // Create the task thread, the workhorses of our show!
        pthread_create(&threads[i], NULL, taskScheduler, &tasks[i]);
    }

    // Join the threads, ensuring they complete their missions!
    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}