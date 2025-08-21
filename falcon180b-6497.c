//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct node{
    int data;
    struct node* next;
}node;

node* front = NULL;
node* rear = NULL;

void enqueue(int data){
    node* new_node = (node*)malloc(sizeof(node));
    if(new_node == NULL){
        printf("Queue is Full!!\n");
        exit(0);
    }
    new_node->data = data;
    new_node->next = NULL;
    if(front == NULL){
        front = new_node;
        rear = new_node;
    }
    else{
        rear->next = new_node;
        rear = new_node;
    }
    printf("%d enqueued to the Queue!!\n", data);
}

void dequeue(){
    if(front == NULL){
        printf("Queue is Empty!!\n");
        exit(0);
    }
    printf("%d dequeued from the Queue!!\n", front->data);
    node* temp = front;
    front = front->next;
    free(temp);
    if(front == NULL){
        rear = NULL;
    }
}

void display(){
    if(front == NULL){
        printf("Queue is Empty!!\n");
        return;
    }
    printf("The Queue is: ");
    node* temp = front;
    while(temp!= NULL){
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main(){
    int ch;
    do{
        printf("Enter 1 to Enqueue\n");
        printf("Enter 2 to Dequeue\n");
        printf("Enter 3 to Display\n");
        printf("Enter 4 to Exit\n");
        scanf("%d", &ch);
        switch(ch){
            case 1:
                int data;
                printf("Enter the data to enqueue: ");
                scanf("%d", &data);
                enqueue(data);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid Choice!!\n");
        }
    }while(1);
    return 0;
}