//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define N 3

int towers[N][N];
sem_t tower_sems[N];

void print_towers() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", towers[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void move_disk(int from, int to) {
    int disk = towers[from][N - 1];
    towers[from][N - 1] = 0;
    towers[to][N - 1] = disk;
}

void tower_of_hanoi(int n, int from, int to, int via) {
    if (n == 1) {
        sem_wait(&tower_sems[from]);
        sem_wait(&tower_sems[to]);
        move_disk(from, to);
        sem_post(&tower_sems[from]);
        sem_post(&tower_sems[to]);
        return;
    }

    tower_of_hanoi(n - 1, from, via, to);
    sem_wait(&tower_sems[from]);
    sem_wait(&tower_sems[to]);
    move_disk(from, to);
    sem_post(&tower_sems[from]);
    sem_post(&tower_sems[to]);
    tower_of_hanoi(n - 1, via, to, from);
}

int main() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            towers[i][j] = 0;
        }
    }

    for (int i = 0; i < N; i++) {
        sem_init(&tower_sems[i], 0, 1);
    }

    print_towers();
    tower_of_hanoi(N, 0, 2, 1);
    print_towers();

    return 0;
}