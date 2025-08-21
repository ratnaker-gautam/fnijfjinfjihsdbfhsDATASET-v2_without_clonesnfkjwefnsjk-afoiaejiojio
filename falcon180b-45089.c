//Falcon-180B DATASET v1.0 Category: Linked list operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* head = NULL;

sem_t lock;

void init() {
    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        sem_init(&lock, 0, 1);
    }
}

void add_node(int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;

    sem_wait(&lock);

    if (head == NULL) {
        head = new_node;
    } else {
        Node* temp = head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }

    sem_post(&lock);
}

void print_list() {
    sem_wait(&lock);

    Node* temp = head;
    printf("List: ");
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    sem_post(&lock);
}

void* thread_func(void* arg) {
    int i;
    for (i = 0; i < 5; i++) {
        add_node(i * 10);
        print_list();
        sleep(1);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    init();

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}