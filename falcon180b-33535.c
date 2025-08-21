//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

//node structure definition
struct node{
    int data;
    struct node* next;
};

//queue structure definition
struct queue{
    struct node* front;
    struct node* rear;
};

//function to create an empty queue
void createQueue(struct queue* q){
    q->front = NULL;
    q->rear = NULL;
}

//function to check if the queue is empty
int isEmpty(struct queue* q){
    if(q->front == NULL){
        return 1;
    }
    else{
        return 0;
    }
}

//function to check if the queue is full
int isFull(struct queue* q){
    struct node* temp = (struct node*)malloc(sizeof(struct node));
    if(temp == NULL){
        return 1;
    }
    else{
        free(temp);
        return 0;
    }
}

//function to add an element to the queue
void enqueue(struct queue* q, int value){
    struct node* temp = (struct node*)malloc(sizeof(struct node));
    if(temp == NULL){
        printf("Queue Overflow\n");
        return;
    }
    temp->data = value;
    temp->next = NULL;
    if(q->front == NULL){
        q->front = temp;
        q->rear = temp;
    }
    else{
        q->rear->next = temp;
        q->rear = temp;
    }
}

//function to remove an element from the queue
int dequeue(struct queue* q){
    int value;
    struct node* temp;
    if(isEmpty(q)){
        printf("Queue Underflow\n");
        return -1;
    }
    temp = q->front;
    value = temp->data;
    q->front = temp->next;
    if(q->front == NULL){
        q->rear = NULL;
    }
    free(temp);
    return value;
}

//function to display the elements in the queue
void display(struct queue* q){
    struct node* temp = q->front;
    if(isEmpty(q)){
        printf("Queue is Empty\n");
        return;
    }
    printf("Queue Elements are: ");
    while(temp!= NULL){
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main(){
    struct queue q;
    createQueue(&q);
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    display(&q);
    printf("Dequeued element: %d\n", dequeue(&q));
    display(&q);
    printf("Dequeued element: %d\n", dequeue(&q));
    display(&q);
    dequeue(&q);
    dequeue(&q);
    printf("Dequeued element: %d\n", dequeue(&q));
    printf("Dequeued element: %d\n", dequeue(&q));
    return 0;
}