//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>

#define NUM_WORKERS 4
#define MAX_WORKER_ID 3
#define MAX_MSG_SIZE 100

typedef struct {
    int id;
    char name[20];
} Worker;

typedef struct {
    int sender_id;
    char msg[MAX_MSG_SIZE];
} Message;

void send_message(int dest_id, char* msg) {
    Message msg_struct;
    msg_struct.sender_id = 0;
    strncpy(msg_struct.msg, msg, MAX_MSG_SIZE);
    printf("Sending message from worker 0 to worker %d: %s\n", dest_id, msg);
}

void handle_message(int src_id, Message msg) {
    printf("Received message from worker %d: %s\n", src_id, msg.msg);
}

void worker_thread(void* arg) {
    Worker* worker = (Worker*) arg;
    printf("Worker %d started\n", worker->id);
    while (1) {
        Message msg;
        recv(worker->id, &msg, sizeof(Message), 0);
        handle_message(msg.sender_id, msg);
    }
}

int main() {
    int i, worker_id;
    pthread_t threads[NUM_WORKERS];
    Worker workers[NUM_WORKERS];

    for (i = 0; i < NUM_WORKERS; i++) {
        workers[i].id = i;
        sprintf(workers[i].name, "Worker %d", i);
        pthread_create(&threads[i], NULL, worker_thread, &workers[i]);
    }

    while (1) {
        char msg[MAX_MSG_SIZE];
        scanf("%s", msg);
        send_message(rand() % NUM_WORKERS, msg);
    }

    return 0;
}