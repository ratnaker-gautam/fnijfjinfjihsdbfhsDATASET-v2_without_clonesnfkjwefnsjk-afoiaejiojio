//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <signal.h>

#define SHM_SIZE 1024
#define SHM_KEY 1234

void cleanup(int signum) {
    // In case of Ctrl+C cleanup shared memory
    shmctl(SHM_KEY, IPC_RMID, NULL);
    exit(0);
}

int main() {
    signal(SIGINT, cleanup); // Catch Ctrl+C to do cleanup

    // Create shared memory
    int shmid = shmget(SHM_KEY, SHM_SIZE, 0666|IPC_CREAT);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    // Attach the shared memory
    char *str = (char*) shmat(shmid, NULL, 0);
    if (str == (char *)(-1)) {
        perror("shmat");
        exit(1);
    }

    // Begin the communication process
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    // Child Process
    if (pid == 0) {
        // Attach to shared memory
        char *child_str = (char*) shmat(shmid, NULL, 0);
        if (child_str == (char *)(-1)) {
            perror("Child shmat");
            exit(1);
        }

        // Write to shared memory
        for (int i = 0; i < 5; ++i) {
            snprintf(child_str, SHM_SIZE, "Message %d from Child", i + 1);
            printf("Child: Written '%s' to shared memory\n", child_str);
            sleep(3); // Simulating some delay
        }

        // Detach from shared memory
        shmdt(child_str);
        return 0; // End child process
    }
    
    // Parent Process
    // Read from shared memory
    for (int i = 0; i < 5; ++i) {
        sleep(2); // Adding delay to simulate waiting for child to write
        printf("Parent: Read from shared memory: '%s'\n", str);
    }

    // Wait for child process to finish
    wait(NULL);
    
    // Detach shared memory as parent process
    shmdt(str);

    // Remove the shared memory segment
    shmctl(shmid, IPC_RMID, NULL);

    return 0; // End of the parent process
}