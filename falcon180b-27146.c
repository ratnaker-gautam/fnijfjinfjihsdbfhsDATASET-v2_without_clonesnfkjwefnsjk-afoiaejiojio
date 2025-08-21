//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

//Node structure definition
struct node{
    int data;
    struct node* next;
};

//Queue structure definition
struct Queue{
    struct node* front;
    struct node* rear;
};

//Function to create an empty queue
void createQueue(struct Queue* q){
    q->front = NULL;
    q->rear = NULL;
}

//Function to check if the queue is empty
int isEmpty(struct Queue* q){
    if(q->front == NULL){
        return 1;
    }
    else{
        return 0;
    }
}

//Function to check if the queue is full
int isFull(struct Queue* q){
    struct node* temp = (struct node*)malloc(sizeof(struct node));
    if(temp == NULL){
        return 1;
    }
    else{
        free(temp);
        return 0;
    }
}

//Function to add an element to the rear of the queue
void enqueue(struct Queue* q, int value){
    struct node* temp = (struct node*)malloc(sizeof(struct node));
    if(temp == NULL){
        printf("Queue is full\n");
        return;
    }
    temp->data = value;
    temp->next = NULL;
    if(isEmpty(q)){
        q->front = temp;
        q->rear = temp;
    }
    else{
        q->rear->next = temp;
        q->rear = temp;
    }
}

//Function to remove an element from the front of the queue
int dequeue(struct Queue* q){
    int value = -1;
    if(isEmpty(q)){
        printf("Queue is empty\n");
        return value;
    }
    struct node* temp = q->front;
    value = temp->data;
    q->front = temp->next;
    free(temp);
    if(isEmpty(q)){
        q->rear = NULL;
    }
    return value;
}

//Function to display the elements in the queue
void display(struct Queue* q){
    if(isEmpty(q)){
        printf("Queue is empty\n");
        return;
    }
    struct node* temp = q->front;
    while(temp!= NULL){
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main(){
    struct Queue q;
    createQueue(&q);
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    display(&q);
    printf("Dequeued element: %d\n", dequeue(&q));
    display(&q);
    printf("Dequeued element: %d\n", dequeue(&q));
    display(&q);
    printf("Dequeued element: %d\n", dequeue(&q));
    display(&q);
    return 0;
}