//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: mind-bending
#include<stdio.h>
#include<stdlib.h>

#define MAX 100

struct Queue{
    int front,rear;
    int arr[MAX];
};

void create(struct Queue* q){
    q->front=-1;
    q->rear=-1;
}

int isEmpty(struct Queue q){
    if(q.front==-1 && q.rear==-1)
        return 1;
    else
        return 0;
}

int isFull(struct Queue q){
    if((q.rear+1)%MAX==q.front)
        return 1;
    else
        return 0;
}

void enqueue(struct Queue* q,int val){
    if(isFull(*q))
        printf("\nQueue is Full!!");
    else if(isEmpty(*q))
        q->front=q->rear=0;
    else{
        q->rear=(q->rear+1)%MAX;
        q->arr[q->rear]=val;
    }
}

int dequeue(struct Queue* q){
    int val;
    if(isEmpty(*q))
        printf("\nQueue is Empty!!");
    else if(q->front==q->rear){
        val=q->arr[q->front];
        q->front=q->rear=-1;
    }
    else{
        val=q->arr[q->front];
        q->front=(q->front+1)%MAX;
    }
    return val;
}

void display(struct Queue q){
    if(isEmpty(q))
        printf("\nQueue is Empty!!");
    else{
        printf("\nElements in the Queue are:");
        int i;
        for(i=q.front;i<=q.rear;i=(i+1)%MAX)
            printf("\t%d",q.arr[i]);
    }
}

int main(){
    struct Queue q;
    create(&q);
    enqueue(&q,1);
    enqueue(&q,2);
    enqueue(&q,3);
    enqueue(&q,4);
    enqueue(&q,5);
    display(q);
    printf("\nElement Dequeued: %d",dequeue(&q));
    display(q);
    printf("\nElement Dequeued: %d",dequeue(&q));
    display(q);
    printf("\nElement Dequeued: %d",dequeue(&q));
    display(q);
    printf("\nElement Dequeued: %d",dequeue(&q));
    display(q);
    printf("\nElement Dequeued: %d",dequeue(&q));
    display(q);
    return 0;
}