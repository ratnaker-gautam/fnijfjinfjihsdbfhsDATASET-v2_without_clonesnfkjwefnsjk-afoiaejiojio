//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int front;
    int rear;
    int count;
} Queue;

void enqueue(Queue *q, Player player) {
    if (q->count == MAX_PLAYERS) {
        printf("Queue is full!\n");
        return;
    }

    q->players[q->rear] = player;
    q->rear = (q->rear + 1) % MAX_PLAYERS;
    q->count++;
}

Player dequeue(Queue *q) {
    if (q->count == 0) {
        printf("Queue is empty!\n");
        return;
    }

    Player player = q->players[q->front];
    q->front = (q->front + 1) % MAX_PLAYERS;
    q->count--;

    return player;
}

void print_queue(Queue *q) {
    printf("Queue:\n");
    for (int i = 0; i < q->count; i++) {
        printf("%s (%d)\n", q->players[i].name, q->players[i].score);
    }
}

int main() {
    Queue players;
    players.front = 0;
    players.rear = 0;
    players.count = 0;

    int choice;
    char name[MAX_NAME_LENGTH];
    int score;

    do {
        printf("1. Enqueue a player\n");
        printf("2. Dequeue a player\n");
        printf("3. Print the queue\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the player's name: ");
                scanf("%s", name);
                printf("Enter the player's score: ");
                scanf("%d", &score);

                Player player;
                strcpy(player.name, name);
                player.score = score;

                enqueue(&players, player);

                break;
            case 2:
                Player dequeued_player = dequeue(&players);

                printf("%s (%d) has been dequeued.\n", dequeued_player.name, dequeued_player.score);

                break;
            case 3:
                print_queue(&players);

                break;
            case 4:
                printf("Exiting...\n");

                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);

    return 0;
}