//Falcon-180B DATASET v1.0 Category: Linked list operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* head = NULL;

sem_t mutex;

void init() {
    sem_init(&mutex, 0, 1);
}

void push(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;

    sem_wait(&mutex);
    newNode->next = head;
    head = newNode;
    sem_post(&mutex);
}

void pop() {
    sem_wait(&mutex);
    Node* temp = head;
    head = head->next;
    free(temp);
    sem_post(&mutex);
}

void printList() {
    sem_wait(&mutex);
    Node* temp = head;
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
    sem_post(&mutex);
}

int main() {
    init();

    pthread_t threadId1, threadId2, threadId3;

    pthread_create(&threadId1, NULL, (void*)push, (void*)5);
    pthread_create(&threadId2, NULL, (void*)push, (void*)10);
    pthread_create(&threadId3, NULL, (void*)push, (void*)15);

    pthread_join(threadId1, NULL);
    pthread_join(threadId2, NULL);
    pthread_join(threadId3, NULL);

    printList();

    pthread_create(&threadId1, NULL, (void*)pop, NULL);
    pthread_create(&threadId2, NULL, (void*)pop, NULL);
    pthread_create(&threadId3, NULL, (void*)pop, NULL);

    pthread_join(threadId1, NULL);
    pthread_join(threadId2, NULL);
    pthread_join(threadId3, NULL);

    printList();

    return 0;
}