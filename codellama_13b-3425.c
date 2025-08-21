//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
    // Create a shared memory segment
    int shmid = shmget(IPC_PRIVATE, 1024, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach the shared memory segment to the process's address space
    void *shm = shmat(shmid, NULL, 0);
    if (shm == (void *) -1) {
        perror("shmat");
        exit(1);
    }

    // Create a message queue
    int msqid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // Child process
    if (pid == 0) {
        // Send a message to the parent process
        struct msgbuf {
            long mtype;
            char mtext[1024];
        } msg;
        msg.mtype = 1;
        snprintf(msg.mtext, sizeof(msg.mtext), "Hello, parent!");
        msgsnd(msqid, &msg, sizeof(msg), 0);

        // Detach the shared memory segment
        shmdt(shm);

        // Exit the child process
        exit(0);
    }

    // Parent process
    else {
        // Receive a message from the child process
        struct msgbuf {
            long mtype;
            char mtext[1024];
        } msg;
        msgrcv(msqid, &msg, sizeof(msg), 1, 0);

        // Print the message
        printf("Received message: %s\n", msg.mtext);

        // Detach the shared memory segment
        shmdt(shm);

        // Wait for the child process to exit
        wait(NULL);

        // Destroy the shared memory segment and message queue
        shmctl(shmid, IPC_RMID, NULL);
        msgctl(msqid, IPC_RMID, NULL);
    }

    return 0;
}