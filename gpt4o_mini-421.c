//GPT-4o-mini DATASET v1.0 Category: Tower of Hanoi Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_DISKS 10

typedef struct {
    int num_disks;
    char source;
    char target;
    char auxiliary;
} TowerOfHanoiArgs;

void* solve_tower_of_hanoi(void* args) {
    TowerOfHanoiArgs* hanoi_args = (TowerOfHanoiArgs*)args;
    int n = hanoi_args->num_disks;
    
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", hanoi_args->source, hanoi_args->target);
        return NULL;
    }
    
    TowerOfHanoiArgs left_args = {n - 1, hanoi_args->source, hanoi_args->auxiliary, hanoi_args->target};
    TowerOfHanoiArgs right_args = {1, hanoi_args->source, hanoi_args->target, hanoi_args->auxiliary};
    TowerOfHanoiArgs final_args = {n - 1, hanoi_args->auxiliary, hanoi_args->target, hanoi_args->source};
    
    pthread_t left_thread, right_thread, final_thread;
    
    // Move n-1 disks from source to auxiliary
    pthread_create(&left_thread, NULL, solve_tower_of_hanoi, (void*)&left_args);
    pthread_join(left_thread, NULL);
    
    // Move the nth disk from source to target
    printf("Move disk %d from %c to %c\n", n, hanoi_args->source, hanoi_args->target);
    
    // Move n-1 disks from auxiliary to target
    pthread_create(&final_thread, NULL, solve_tower_of_hanoi, (void*)&final_args);
    pthread_join(final_thread, NULL);
    
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number_of_disks>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int num_disks = atoi(argv[1]);
    
    if (num_disks < 1 || num_disks > MAX_DISKS) {
        fprintf(stderr, "Please provide a number between 1 and %d\n", MAX_DISKS);
        return EXIT_FAILURE;
    }
  
    TowerOfHanoiArgs hanoi_args = {num_disks, 'A', 'C', 'B'};
    
    pthread_t main_thread;
    pthread_create(&main_thread, NULL, solve_tower_of_hanoi, (void*)&hanoi_args);
    pthread_join(main_thread, NULL);

    return EXIT_SUCCESS;
}