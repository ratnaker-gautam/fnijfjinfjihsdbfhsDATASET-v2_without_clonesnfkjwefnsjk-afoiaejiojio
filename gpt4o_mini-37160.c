//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100
#define TASK_INTERVAL 5 // In seconds

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    time_t scheduled_time;  
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex;

void* task_runner(void* arg) {
    Task* task = (Task*)arg;
    
    while (1) {
        time_t current_time = time(NULL);
        if (current_time >= task->scheduled_time) {
            printf("Task '%s': %s\n", task->name, task->description);
            break;
        }
        sleep(1);
    }
    return NULL;
}

void schedule_task(const char* name, const char* description, int delay) {
    pthread_mutex_lock(&task_mutex);
    
    if (task_count < MAX_TASKS) {
        Task* new_task = &task_list[task_count++];
        strncpy(new_task->name, name, MAX_NAME_LEN);
        strncpy(new_task->description, description, MAX_DESC_LEN);
        new_task->scheduled_time = time(NULL) + delay;
        
        pthread_t thread;
        pthread_create(&thread, NULL, task_runner, new_task);
        pthread_detach(thread);
    } else {
        printf("Max task limit reached. Cannot schedule new task.\n");
    }
    
    pthread_mutex_unlock(&task_mutex);
}

void list_tasks() {
    pthread_mutex_lock(&task_mutex);
    printf("\nScheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("-%s (in %ld seconds): %s\n", task_list[i].name, 
               (long)(task_list[i].scheduled_time - time(NULL)), 
               task_list[i].description);
    }
    pthread_mutex_unlock(&task_mutex);
}

void signal_handler(int signal) {
    printf("\nCaught signal %d, cleaning up...\n", signal);
    exit(0);
}

void initialize() {
    signal(SIGINT, signal_handler);
    pthread_mutex_init(&task_mutex, NULL);
}

int main() {
    initialize();
    char command[100];
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    
    while (1) {
        printf("\nEnter task details in the following format:\n");
        printf("'task_name;task_description;delay_in_seconds'\n");
        printf("Type 'show' to list all scheduled tasks or 'exit' to quit.\n");
        printf("> ");
        
        fgets(command, 100, stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character
        
        if (strcmp(command, "show") == 0) {
            list_tasks();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Task Scheduler...\n");
            break;
        } else {
            char* token = strtok(command, ";");
            if (token != NULL) {
                strncpy(name, token, MAX_NAME_LEN);
                
                token = strtok(NULL, ";");
                if (token != NULL) {
                    strncpy(description, token, MAX_DESC_LEN);
                    
                    token = strtok(NULL, ";");
                    if (token != NULL) {
                        int delay = atoi(token);
                        schedule_task(name, description, delay);
                    } else {
                        printf("Delay not specified. Task scheduling failed.\n");
                    }
                } else {
                    printf("Description not specified. Task scheduling failed.\n");
                }
            } else {
                printf("No input provided. Try again.\n");
            }
        }
    }
    
    pthread_mutex_destroy(&task_mutex);
    return 0;
}