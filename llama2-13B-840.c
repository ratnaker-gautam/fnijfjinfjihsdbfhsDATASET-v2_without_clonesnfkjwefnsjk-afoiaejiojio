//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <utime.h>

#define MSG_QUEUE_SIZE 1024
#define MSG_BUFFER_SIZE 256

struct message {
    int type;
    char data[MSG_BUFFER_SIZE];
};

#define MSG_TYPE_DATA 0x01
#define MSG_TYPE_ACK 0x02

#define PROCESS_ID 1
#define PARENT_PID 0

int shm_id = -1;
int shm_ptr = -1;
int listener_pid = -1;
int sender_pid = -1;

void* shm_create(void) {
    key_t key = IPC_PRIVATE;
    int shmid = shmget(key, MSG_QUEUE_SIZE, IPC_CREAT | 0644);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }
    shm_id = shmid;
    shm_ptr = shmat(shmid, NULL, 0);
    if (shm_ptr == (void*)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }
    return shm_ptr;
}

void shm_send(int type, char* data) {
    struct message msg;
    msg.type = type;
    memcpy(msg.data, data, MSG_BUFFER_SIZE);
    if (msync(shm_ptr, sizeof(struct message), MS_ASYNC) == -1) {
        perror("msync");
    }
    if (shmdt(shm_ptr) == -1) {
        perror("shmdt");
    }
    shm_ptr = -1;
}

void* shm_recv(void) {
    struct message* msg = (struct message*)shm_ptr;
    if (msg == NULL) {
        return NULL;
    }
    if (msync(shm_ptr, sizeof(*msg), MS_ASYNC) == -1) {
        perror("msync");
    }
    if (shmdt(shm_ptr) == -1) {
        perror("shmdt");
    }
    shm_ptr = -1;
    return msg->data;
}

void shm_listen(void) {
    listener_pid = fork();
    if (listener_pid == 0) {
        close(shm_id);
        shm_ptr = shmat(shm_id, NULL, 0);
        while (1) {
            struct message* msg = (struct message*)shm_ptr;
            if (msg == NULL) {
                continue;
            }
            switch (msg->type) {
                case MSG_TYPE_DATA:
                    // process data
                    break;
                case MSG_TYPE_ACK:
                    // send ack
                    break;
                default:
                    // ignore other messages
                    break;
            }
            shm_free(msg);
        }
    } else {
        close(shm_id);
        shm_ptr = shmat(shm_id, NULL, 0);
        shm_send(MSG_TYPE_DATA, "Hello, world!");
    }
}

void shm_free(struct message* msg) {
    free(msg);
}

int main(void) {
    shm_create();
    shm_listen();
    return 0;
}