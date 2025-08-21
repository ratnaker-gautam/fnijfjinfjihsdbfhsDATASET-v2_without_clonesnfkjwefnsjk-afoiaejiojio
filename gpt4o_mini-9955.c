//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Cryptic
#include <stdio.h>     
#include <stdlib.h>    
#include <pthread.h>   
#include <string.h>    
#include <unistd.h>    

#define MAX_THREADS 5  
#define BUFFER_SIZE 10  

int buffer[BUFFER_SIZE]; 
int count = 0;          

pthread_mutex_t mutex;  
pthread_cond_t full;    
pthread_cond_t empty;   

void *producer(void *arg) { 
    int i;              
    for (i = 0; i < 20; i++) { 
        pthread_mutex_lock(&mutex); 
        
        while (count == BUFFER_SIZE) {
            pthread_cond_wait(&empty, &mutex);
        }
        buffer[count++] = i; 
        printf("Producer %ld produced %d\n", (long)arg, i); 
        
        pthread_cond_signal(&full); 
        pthread_mutex_unlock(&mutex); 
        sleep(1); 
    }
    pthread_exit(0);
}

void *consumer(void *arg) { 
    int i;              
    for (i = 0; i < 20; i++) { 
        pthread_mutex_lock(&mutex);
        
        while (count == 0) {
            pthread_cond_wait(&full, &mutex);
        }
        int item = buffer[--count]; 
        printf("Consumer %ld consumed %d\n", (long)arg, item);

        pthread_cond_signal(&empty); 
        pthread_mutex_unlock(&mutex); 
        sleep(2);
    }
    pthread_exit(0);
}

int main() { 
    pthread_t producers[MAX_THREADS]; 
    pthread_t consumers[MAX_THREADS]; 
    pthread_mutex_init(&mutex, NULL); 
    pthread_cond_init(&full, NULL);    
    pthread_cond_init(&empty, NULL);    

    for (long i = 0; i < MAX_THREADS; i++) {
        pthread_create(&producers[i], NULL, producer, (void *)i); 
        pthread_create(&consumers[i], NULL, consumer, (void *)i); 
    }

    for (int i = 0; i < MAX_THREADS; i++) {  
        pthread_join(producers[i], NULL);    
        pthread_join(consumers[i], NULL);    
    }

    pthread_mutex_destroy(&mutex); 
    pthread_cond_destroy(&empty); 
    pthread_cond_destroy(&full); 

    return 0; 
}