//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

struct shmseg {
    int len;
    int readpos;
    int writepos;
    char buf[4096];
};

int main() {
    int shmid;
    struct shmseg *shmp;

    key_t key = ftok("shmem", 'x');
    if (key == -1) {
        perror("ftok failed");
        exit(1);
    }

    shmid = shmget(key, sizeof(struct shmseg), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget failed");
        exit(1);
    }

    shmp = (struct shmseg *)shmat(shmid, NULL, 0);
    if (shmp == (struct shmseg *)-1) {
        perror("shmat failed");
        exit(1);
    }

    int n, len;
    char buf[4096];

    printf("Enter some text to be shared:\n");
    n = read(0, buf, sizeof(buf));
    if (n == -1) {
        perror("read failed");
        exit(1);
    }

    shmp->len = n;
    memcpy(shmp->buf, buf, n);
    shmp->writepos = n;

    printf("Text shared.  Press enter to continue.\n");
    getchar();

    shmdt(shmp);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}