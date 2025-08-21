//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 100
#define DELAY_BETWEEN_CHARACTERS 200

char message[MAX_MESSAGE_LENGTH];
int message_length = 0;

sem_t mutex;
sem_t empty;
sem_t full;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, MAX_CLIENTS);
    sem_init(&full, 0, 0);
}

void* producer(void* arg) {
    int client_id = *(int*) arg;
    char input_message[MAX_MESSAGE_LENGTH];
    printf("Client %d, enter your message: ", client_id);
    fgets(input_message, MAX_MESSAGE_LENGTH, stdin);

    strcpy(message, input_message);
    message_length = strlen(message);

    printf("Client %d has sent message: %s\n", client_id, message);

    sem_post(&full);
    sem_wait(&empty);

    pthread_exit(0);
}

void* consumer(void* arg) {
    int client_id = *(int*) arg;

    sem_wait(&full);
    sem_post(&empty);

    printf("Client %d, your message is: ", client_id);

    for (int i = 0; i < message_length; i++) {
        printf("%c", message[i]);
        usleep(DELAY_BETWEEN_CHARACTERS * 1000);
    }

    printf("\n");

    pthread_exit(0);
}

int main() {
    init_semaphores();

    pthread_t producers[MAX_CLIENTS];
    pthread_t consumers[MAX_CLIENTS];

    for (int i = 0; i < MAX_CLIENTS; i++) {
        pthread_create(&producers[i], NULL, producer, (void*) &i);
        pthread_create(&consumers[i], NULL, consumer, (void*) &i);
    }

    for (int i = 0; i < MAX_CLIENTS; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    return 0;
}