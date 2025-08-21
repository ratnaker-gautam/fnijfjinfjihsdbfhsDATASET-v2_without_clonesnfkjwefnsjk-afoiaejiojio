//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define MAX_TASKS 10
#define TASK_BUFFER_SIZE 256

typedef struct {
    int id;
    char command[TASK_BUFFER_SIZE];
    int completed;
    char result[TASK_BUFFER_SIZE];
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex = PTHREAD_MUTEX_INITIALIZER;

void* worker_thread(void* arg) {
    while (1) {
        pthread_mutex_lock(&task_mutex);
        
        // Find a task to work on
        for (int i = 0; i < MAX_TASKS; i++) {
            if (!task_list[i].completed) {
                task_list[i].completed = 1;
                pthread_mutex_unlock(&task_mutex);
                
                // Process the task
                printf("Worker is processing task ID %d with command: %s\n", task_list[i].id, task_list[i].command);
                sleep(2);  // Simulating task processing time
                snprintf(task_list[i].result, TASK_BUFFER_SIZE, "Result of %s", task_list[i].command);
                
                printf("Worker completed task ID %d\n", task_list[i].id);
                pthread_mutex_lock(&task_mutex);
                task_list[i].completed = 2;  // Mark as completed
                break;
            }
        }
        
        pthread_mutex_unlock(&task_mutex);
        sleep(1);  // Prevent busy waiting
    }
    
    return NULL;
}

void* client_thread(void* arg) {
    int client_id = *((int*)arg);
    char command[TASK_BUFFER_SIZE];
    
    for (int i = 0; i < 5; i++) {
        snprintf(command, TASK_BUFFER_SIZE, "Task from client %d - %d", client_id, i);
        
        pthread_mutex_lock(&task_mutex);
        
        if (task_count < MAX_TASKS) {
            task_list[task_count].id = task_count;
            strcpy(task_list[task_count].command, command);
            task_list[task_count].completed = 0;
            task_count++;
            printf("Client %d added task: %s (ID: %d)\n", client_id, command, task_count - 1);
        } else {
            printf("Client %d could not add task: %s (task limit reached)\n", client_id, command);
        }
        
        pthread_mutex_unlock(&task_mutex);
        sleep(1);  // Adding tasks at intervals
    }
    
    return NULL;
}

int main() {
    pthread_t worker;
    pthread_t clients[3];
    int client_ids[3] = {0, 1, 2};

    // Create worker thread
    pthread_create(&worker, NULL, worker_thread, NULL);

    // Create client threads
    for (int i = 0; i < 3; i++) {
        pthread_create(&clients[i], NULL, client_thread, &client_ids[i]);
    }

    // Wait for client threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(clients[i], NULL);
    }

    // Since worker runs indefinitely, we join it after the clients finish
    // In a real application, you'd want a more graceful shutdown/distribution strategy
    sleep(10);  // Let the worker finish remaining tasks
    pthread_cancel(worker);
    pthread_join(worker, NULL);

    printf("Final Task Results:\n");
    for (int i = 0; i < task_count; i++) {
        if (task_list[i].completed == 2) {
            printf("Task ID: %d Command: %s Result: %s\n", task_list[i].id, task_list[i].command, task_list[i].result);
        }
    }

    return 0;
}