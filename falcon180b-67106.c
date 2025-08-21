//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_THREADS 10

typedef struct {
    char* event;
    int thread_id;
    struct tm timestamp;
} Event;

typedef struct {
    int id;
    pthread_t thread;
} Thread;

static pthread_mutex_t event_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t event_cond = PTHREAD_COND_INITIALIZER;
static int event_count = 0;
static Event events[MAX_EVENTS];

static void log_event(const char* event, int thread_id) {
    struct tm now;
    time_t t = time(NULL);
    localtime_r(&t, &now);

    pthread_mutex_lock(&event_mutex);
    while (event_count >= MAX_EVENTS) {
        pthread_cond_wait(&event_cond, &event_mutex);
    }
    events[event_count].event = strdup(event);
    events[event_count].thread_id = thread_id;
    events[event_count].timestamp = now;
    event_count++;
    pthread_mutex_unlock(&event_mutex);

    printf("[%d] %s - %d\n", thread_id, event, event_count - 1);
}

static void* thread_func(void* arg) {
    Thread* thread = (Thread*)arg;
    int thread_id = thread->id;

    for (int i = 0; i < 10; i++) {
        log_event(thread_id == 0? "Thread 1 event" : "Thread 2 event", thread_id);
        sleep(1);
    }

    return NULL;
}

int main() {
    Thread threads[MAX_THREADS];
    int thread_ids[MAX_THREADS] = {0, 1};

    for (int i = 0; i < MAX_THREADS; i++) {
        threads[i].id = thread_ids[i];
        pthread_create(&threads[i].thread, NULL, thread_func, &threads[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i].thread, NULL);
    }

    return 0;
}