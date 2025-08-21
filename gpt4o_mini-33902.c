//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

typedef struct {
    void (*taskFunction)(void);
    float interval;   // Interval in seconds
    time_t lastRun;   // Last execution time
    int isActive;     // If the task is active
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int taskCount;
    sem_t schedulerLock;
} TaskScheduler;

TaskScheduler scheduler;

// Function declarations
void initScheduler();
void addTask(void (*taskFunction)(void), float interval);
void *runScheduler(void *arg);
void sampleTask1();
void sampleTask2();
void sleepRandom();

// Main function
int main() {
    pthread_t schedulerThread;

    initScheduler();

    // Adding example tasks
    addTask(sampleTask1, 3.0);  // Task 1 executes every 3 seconds
    addTask(sampleTask2, 5.0);  // Task 2 executes every 5 seconds

    // Start the scheduler
    pthread_create(&schedulerThread, NULL, runScheduler, NULL);
    
    // Keep the main thread active
    pthread_join(schedulerThread, NULL);
    
    return 0;
}

// Initialize the task scheduler
void initScheduler() {
    scheduler.taskCount = 0;
    sem_init(&scheduler.schedulerLock, 0, 1);
}

// Add a new task to the scheduler
void addTask(void (*taskFunction)(void), float interval) {
    if (scheduler.taskCount >= MAX_TASKS) {
        fprintf(stderr, "Task limit reached, cannot add more tasks.\n");
        return;
    }
    
    sem_wait(&scheduler.schedulerLock);
    
    Task newTask;
    newTask.taskFunction = taskFunction;
    newTask.interval = interval;
    newTask.lastRun = time(NULL) - interval;  // To run immediately on scheduler start
    newTask.isActive = 1;

    scheduler.tasks[scheduler.taskCount++] = newTask;

    sem_post(&scheduler.schedulerLock);
}

// Scheduler function that runs in a separate thread
void *runScheduler(void *arg) {
    while (1) {
        time_t currentTime = time(NULL);

        sem_wait(&scheduler.schedulerLock);
        for (int i = 0; i < scheduler.taskCount; i++) {
            Task *task = &scheduler.tasks[i];
            if (task->isActive && difftime(currentTime, task->lastRun) >= task->interval) {
                task->taskFunction();
                task->lastRun = currentTime;
            }
        }
        sem_post(&scheduler.schedulerLock);
        
        // Sleep for a while to prevent busy-waiting
        usleep(100000);  // 100ms
    }
}

// Sample task 1
void sampleTask1() {
    printf("Sample Task 1 executed at %s", ctime(&(time_t){time(NULL)}));
    sleepRandom();  // Simulate some random delay
}

// Sample task 2
void sampleTask2() {
    printf("Sample Task 2 executed at %s", ctime(&(time_t){time(NULL)}));
    sleepRandom();  // Simulate some random delay
}

// Function to sleep for a random duration
void sleepRandom() {
    int sleepTime = rand() % 3 + 1;  // Sleep between 1 and 3 seconds
    sleep(sleepTime);
}