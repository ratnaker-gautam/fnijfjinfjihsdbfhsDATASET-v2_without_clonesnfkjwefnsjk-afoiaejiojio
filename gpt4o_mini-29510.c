//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5 // max elements in the queue
#define NAME_LEN 50 // max length for name of the character

typedef struct Character {
    char name[NAME_LEN];
    int cyberCode; // Unique code for each character
    int rank; // Rank in the cyber hierarchy
} Character;

typedef struct Queue {
    int front, rear;
    Character items[MAX];
} Queue;

// Function prototypes
void initializeQueue(Queue* q);
int isFull(Queue* q);
int isEmpty(Queue* q);
void enqueue(Queue* q, Character character);
Character dequeue(Queue* q);
void displayQueue(Queue* q);
void cyberPunkCharacter(char* name, int code, int rank);

int main() {
    Queue q;
    initializeQueue(&q);

    // Creating cyberpunk characters
    cyberPunkCharacter("Neon Blade", 101, 5);
    cyberPunkCharacter("VR Ghost", 102, 3);
    cyberPunkCharacter("Punk Hacker", 103, 4);
    cyberPunkCharacter("Synthwave Rider", 104, 2);
    cyberPunkCharacter("Augmented Assassin", 105, 1);

    // Displaying queue
    displayQueue(&q);

    // Dequeueing characters
    printf("\nRemoving characters from queue...\n");
    while (!isEmpty(&q)) {
        Character removed = dequeue(&q);
        printf("Removed: %s with CyberCode: %d and Rank: %d\n", removed.name, removed.cyberCode, removed.rank);
    }

    return 0;
}

void initializeQueue(Queue* q) {
    q->front = -1;
    q->rear = -1;
}

int isFull(Queue* q) {
    return (q->rear + 1) % MAX == q->front;
}

int isEmpty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, Character character) {
    if (isFull(q)) {
        printf("Queue is full! Cannot add more cyber warriors.\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = 0; // Set front to 0 if queue was empty
    }
    q->rear = (q->rear + 1) % MAX;
    q->items[q->rear] = character;
    printf("Added: %s to the queue. CyberCode: %d, Rank: %d\n", character.name, character.cyberCode, character.rank);
}

Character dequeue(Queue* q) {
    Character character;
    if (isEmpty(q)) {
        printf("Queue is empty! No more cyber warriors to remove.\n");
        return character; // return an empty character
    }
    character = q->items[q->front];
    if (q->front == q->rear) {
        q->front = -1; // Reset when queue is empty after dequeue
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX; // move front to the next position
    }
    return character;
}

void cyberPunkCharacter(char* name, int code, int rank) {
    static Queue q; // Static queue maintains state between calls
    Character character;
    strcpy(character.name, name);
    character.cyberCode = code;
    character.rank = rank;
    enqueue(&q, character);
}

void displayQueue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty! No characters to display.\n");
        return;
    }
    printf("Current Queue:\n");
    for (int i = q->front; i != q->rear + 1; i = (i + 1) % MAX) {
        printf("Character: %s, CyberCode: %d, Rank: %d\n", q->items[i].name, q->items[i].cyberCode, q->items[i].rank);
    }
}