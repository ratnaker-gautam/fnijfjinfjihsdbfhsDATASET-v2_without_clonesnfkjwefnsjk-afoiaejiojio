//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_DISKS 4

struct disk {
    int size;
    char from;
    char to;
};

void *move_disk(void *arg) {
    struct disk *disk = (struct disk *)arg;
    int i;

    for (i = disk->size - 1; i >= 0; i--) {
        printf("Moving disk %d from %c to %c\n", disk->size, disk->from, disk->to);
        sleep(1);
    }

    printf("Disk %d moved from %c to %c\n", disk->size, disk->from, disk->to);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_DISKS];
    struct disk disks[NUM_DISKS];

    disks[0].size = 4;
    disks[0].from = 'A';
    disks[0].to = 'C';

    disks[1].size = 3;
    disks[1].from = 'A';
    disks[1].to = 'B';

    disks[2].size = 2;
    disks[2].from = 'B';
    disks[2].to = 'C';

    disks[3].size = 1;
    disks[3].from = 'A';
    disks[3].to = 'B';

    int i;
    for (i = 0; i < NUM_DISKS; i++) {
        pthread_create(&threads[i], NULL, move_disk, (void *)&disks[i]);
    }

    for (i = 0; i < NUM_DISKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}