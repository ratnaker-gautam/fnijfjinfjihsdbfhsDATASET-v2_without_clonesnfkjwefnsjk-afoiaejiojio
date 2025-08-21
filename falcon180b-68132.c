//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10

typedef struct {
    pthread_t thread_id;
    char *name;
    int stack_size;
    int priority;
} thread_info;

thread_info threads[MAX_THREADS];
int num_threads = 0;

void *monitor_thread(void *arg) {
    int i;
    for(i=0; i<num_threads; i++) {
        thread_info *thread = &threads[i];
        int pid = getpid();
        char cmd[1024];
        sprintf(cmd, "ps -p %d -o rss= | awk '{print $1}'", pid);
        FILE *fp = popen(cmd, "r");
        if(fp!= NULL) {
            char buf[1024];
            fgets(buf, sizeof(buf), fp);
            int ram_usage = atoi(buf);
            printf("Thread %s is using %d bytes of RAM\n", thread->name, ram_usage);
        }
        pclose(fp);
    }
    return NULL;
}

void add_thread(char *name, int stack_size, int priority) {
    if(num_threads >= MAX_THREADS) {
        printf("Error: Maximum number of threads reached\n");
        return;
    }
    thread_info *thread = &threads[num_threads];
    thread->name = strdup(name);
    thread->stack_size = stack_size;
    thread->priority = priority;
    num_threads++;
}

int main() {
    add_thread("Main thread", 8192, 0);
    pthread_t monitor_thread_id;
    pthread_create(&monitor_thread_id, NULL, monitor_thread, NULL);
    while(1) {
        sleep(5);
    }
    return 0;
}