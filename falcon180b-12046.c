//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: light-weight
#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include<math.h>

#define SIZE 1000000
#define MAX_THREADS 8

int A[SIZE];
int B[SIZE];
int C[SIZE];

void init(){
    int i;
    for(i=0;i<SIZE;i++){
        A[i] = i;
        B[i] = 0;
        C[i] = 0;
    }
}

void sum(int start, int end){
    int i;
    for(i=start;i<=end;i++){
        C[i] = A[i] + B[i];
    }
}

void *runner(void *param){
    int id = *(int*)param;
    int start = SIZE/MAX_THREADS*id;
    int end = start + SIZE/MAX_THREADS;
    if(id == MAX_THREADS-1){
        end = SIZE;
    }
    sum(start, end);
}

int main(){
    int i;
    double start_time, end_time;

    init();

    pthread_t threads[MAX_THREADS];

    for(i=0;i<MAX_THREADS;i++){
        pthread_create(&threads[i], NULL, runner, (void*)&i);
    }

    for(i=0;i<MAX_THREADS;i++){
        pthread_join(threads[i], NULL);
    }

    end_time = clock();

    double time_taken = (double)(end_time - start_time)/CLOCKS_PER_SEC;

    printf("\nTime taken: %lf seconds\n", time_taken);

    return 0;
}