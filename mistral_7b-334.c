//MISTRAL-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define FIB_SIZE 41
#define SHM_KEY 1234

typedef struct {
    int fib[FIB_SIZE];
    int index;
} FibStruct;

void fibonacci(FibStruct *fib) {
    fib->fib[0] = 0;
    fib->fib[1] = 1;
    fib->index = 2;

    while (fib->index < FIB_SIZE) {
        fib->fib[fib->index] = fib->fib[fib->index - 1] + fib->fib[fib->index - 2];
        fib->index++;
    }
}

void print_fibonacci(FibStruct *fib) {
    int i;

    printf("Fibonacci sequence of length %d:\n", FIB_SIZE);
    for (i = 0; i < FIB_SIZE; i++) {
        printf("%d ", fib->fib[i]);
    }
    printf("\n");
}

void visualize_fibonacci(FibStruct *fib) {
    int i, j;
    char *str;
    key_t shmid;
    int shmflg = 0666 | IPC_CREAT;

    shmid = shmget(SHM_KEY, FIB_SIZE * 2 + 1, shmflg);

    if (shmid < 0) {
        perror("Error creating shared memory segment");
        exit(1);
    }

    str = (char *) shmget(SHM_KEY, FIB_SIZE * 2 + 1, 0);

    if (str == NULL) {
        perror("Error attaching shared memory segment");
        exit(1);
    }

    memset(str, ' ', FIB_SIZE * 2 + 1);

    for (i = 0; i < FIB_SIZE; i++) {
        j = fib->fib[i];
        str[i] = '*';
        for (; j > 0; j--) {
            str[i + fib->fib[i]--] = '*';
        }
    }

    printf("Visualization of Fibonacci sequence:\n");
    write(STDOUT_FILENO, str, FIB_SIZE * 2 + 1);
    printf("\n");

    shmdt(str);
    shmctl(shmid, IPC_RMID, 0);
}

int main() {
    FibStruct fib;

    fibonacci(&fib);
    print_fibonacci(&fib);
    visualize_fibonacci(&fib);

    return 0;
}