//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5   // Maximum size of the queue

// Structure to represent a ticket
typedef struct Ticket {
    int ticketNumber;
    char customerName[30];
} Ticket;

// Structure to represent the queue
typedef struct Queue {
    Ticket tickets[MAX];
    int front;
    int rear;
} Queue;

// Function to initialize the queue
void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

// Function to check if the queue is full
int isFull(Queue *q) {
    return (q->rear + 1) % MAX == q->front;
}

// Function to check if the queue is empty
int isEmpty(Queue *q) {
    return q->front == -1;
}

// Function to add a ticket to the queue
void enqueue(Queue *q, Ticket ticket) {
    if (isFull(q)) {
        printf("Queue is full! Unable to add ticket for %s.\n", ticket.customerName);
        return;
    }
    if (isEmpty(q)) {
        q->front = 0; // First ticket added
    }
    q->rear = (q->rear + 1) % MAX;
    q->tickets[q->rear] = ticket;
    printf("Ticket for %s added to the queue! Ticket number: %d\n", ticket.customerName, ticket.ticketNumber);
}

// Function to remove a ticket from the queue
Ticket dequeue(Queue *q) {
    Ticket removedTicket;
    if (isEmpty(q)) {
        printf("Queue is empty! No tickets to remove.\n");
        removedTicket.ticketNumber = -1; // Indicates removal failure
        return removedTicket;
    }
    removedTicket = q->tickets[q->front];
    if (q->front == q->rear) {
        q->front = -1; // Queue is now empty
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX;
    }
    printf("Ticket for %s removed from the queue!\n", removedTicket.customerName);
    return removedTicket;
}

// Function to display the queue
void displayQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("No tickets in the queue.\n");
        return;
    }
    printf("Tickets in queue:\n");
    int i = q->front;
    while (1) {
        printf("Ticket Number: %d, Customer Name: %s\n", q->tickets[i].ticketNumber, q->tickets[i].customerName);
        if (i == q->rear) {
            break;
        }
        i = (i + 1) % MAX;
    }
}

// Main function demonstrating the ticket queue operations
int main() {
    Queue ticketQueue;
    initQueue(&ticketQueue); // Initialize the ticket queue

    // Sample ticket data
    Ticket ticket1 = {1, "Alice"};
    Ticket ticket2 = {2, "Bob"};
    Ticket ticket3 = {3, "Charlie"};
    Ticket ticket4 = {4, "David"};
    Ticket ticket5 = {5, "Eve"};
    Ticket ticket6 = {6, "Frank"};

    // Enqueue tickets
    enqueue(&ticketQueue, ticket1);
    enqueue(&ticketQueue, ticket2);
    enqueue(&ticketQueue, ticket3);
    enqueue(&ticketQueue, ticket4);
    enqueue(&ticketQueue, ticket5);
    enqueue(&ticketQueue, ticket6); // This should show that the queue is full

    // Display queue contents
    displayQueue(&ticketQueue);

    // Dequeue some tickets
    dequeue(&ticketQueue);
    dequeue(&ticketQueue);

    // Display queue contents again
    displayQueue(&ticketQueue);

    // Enqueue more tickets
    enqueue(&ticketQueue, ticket6); // Now there's space for this ticket
    displayQueue(&ticketQueue);

    return 0;
}