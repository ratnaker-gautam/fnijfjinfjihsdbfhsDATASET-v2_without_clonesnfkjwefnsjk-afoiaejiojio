//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>
#include <sys/time.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_SIZE 1024
#define MAX_THREADS 10
#define TRUE 1
#define FALSE 0

struct node{
    char *data;
    int length;
    struct node *next;
};

typedef struct node node;

node *head = NULL;
node *tail = NULL;

sem_t mutex;

void init_mutex(){
    sem_init(&mutex, 0, 1);
}

void lock_mutex(){
    sem_wait(&mutex);
}

void unlock_mutex(){
    sem_post(&mutex);
}

void push(char *data, int length){
    node *new_node = (node*)malloc(sizeof(node));
    new_node->data = (char*)malloc(length*sizeof(char));
    strcpy(new_node->data, data);
    new_node->length = length;
    new_node->next = NULL;

    lock_mutex();

    if(head == NULL){
        head = new_node;
        tail = new_node;
    }
    else{
        tail->next = new_node;
        tail = new_node;
    }

    unlock_mutex();
}

void* thread_function(void* arg){
    char *data;
    int length;

    while(TRUE){
        lock_mutex();

        if(head!= NULL){
            data = head->data;
            length = head->length;
            head = head->next;
            unlock_mutex();

            printf("Thread %d received data: %s\n", (int)arg, data);

            free(data);
        }
        else{
            unlock_mutex();
            break;
        }
    }

    return NULL;
}

int main(){
    int i;
    pthread_t threads[MAX_THREADS];

    init_mutex();

    for(i=0; i<MAX_THREADS; i++){
        pthread_create(&threads[i], NULL, thread_function, (void*)i);
    }

    while(TRUE){
        char buffer[MAX_SIZE];
        int bytes_received;

        bytes_received = recv(0, buffer, MAX_SIZE, 0);

        if(bytes_received <= 0){
            break;
        }

        push(buffer, bytes_received);
    }

    for(i=0; i<MAX_THREADS; i++){
        pthread_join(threads[i], NULL);
    }

    return 0;
}