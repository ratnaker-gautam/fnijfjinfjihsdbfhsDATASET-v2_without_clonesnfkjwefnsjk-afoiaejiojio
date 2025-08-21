//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define MAX_INT 2147483647
#define N 10

struct SubArray {
    int start;
    int end;
    int sum;
};

key_t key;
int shmid;

void main() {
    int arr[N] = {-2,1,-3,4,-1,2,1,-5,4};
    int i, max_sum, temp_sum, start, end;
    struct SubArray max_subarray;

    key = ftok("./", 65);
    shmid = shmget(key, sizeof(struct SubArray), 0644 | IPC_CREAT);

    shmctl(shmid, IPC_SET, (struct shmctl *)0);
    struct SubArray *subarray = shmat(shmid, 0, 0);

    max_sum = temp_sum = 0;
    start = 0;
    end = 0;

    for (i = 0; i < N; i++) {
        temp_sum += arr[i];
        if (temp_sum < 0) {
            temp_sum = 0;
            i--;
            continue;
        }
        if (temp_sum > max_sum) {
            max_sum = temp_sum;
            start = i - (i > 0 ? i - 1 : 0);
            end = i;
        }
    }

    printf("Maximum subarray sum is %d\n", max_sum);
    printf("Subarray is ");
    for (i = start; i <= end; i++)
        printf("%d ", arr[i]);
    printf("\n");

    shmdt(subarray);
    shmctl(shmid, IPC_RMID, 0);
}