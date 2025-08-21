//Falcon2-11B DATASET v1.0 Category: Hexadecimal Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

typedef struct {
    int thread_id;
    int thread_num;
    int num;
} thread_data;

void* hex_converter(void* arg) {
    thread_data* data = (thread_data*)arg;
    int num = data->num;
    int result = 0;
    int i;
    for(i = 0; i < 4; i++) {
        int digit = num % 16;
        if(digit < 10) {
            result = result * 16 + digit;
        } else {
            result = result * 16 + digit - 10;
        }
        num = num / 16;
    }
    data->thread_id = pthread_self();
    data->thread_num = data->thread_id / 2;
    data->num = result;
    return NULL;
}

int main() {
    int num = 1234;
    int thread_num = 4;
    int thread_id;
    int result;
    pthread_t threads[thread_num];
    thread_data data[thread_num];
    for(int i = 0; i < thread_num; i++) {
        data[i].thread_id = i + 1;
        data[i].thread_num = i + 1;
        data[i].num = num;
        pthread_create(&threads[i], NULL, hex_converter, (void*)&data[i]);
    }
    for(int i = 0; i < thread_num; i++) {
        pthread_join(threads[i], NULL);
    }
    for(int i = 0; i < thread_num; i++) {
        printf("Thread %d: %d\n", data[i].thread_num, data[i].num);
    }
    return 0;
}