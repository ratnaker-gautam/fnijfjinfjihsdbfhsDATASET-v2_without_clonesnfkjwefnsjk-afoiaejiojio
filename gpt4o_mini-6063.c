//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int health;
    int strength;
} Player;

typedef struct {
    Position position;
    int loot;
} Room;

Player player;
Room rooms[MAX_ROOMS];

void initPlayer() {
    player.position.x = WIDTH / 2;
    player.position.y = HEIGHT / 2;
    player.health = 100;
    player.strength = 10;
}

void generateRooms() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].position.x = rand() % (WIDTH - 3) + 1;
        rooms[i].position.y = rand() % (HEIGHT - 3) + 1;
        rooms[i].loot = rand() % 50 + 10; // Loot value between 10 and 59
    }
}

void drawMap() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.position.x && y == player.position.y) {
                printf("P");
            } else {
                int isRoom = 0;
                for (int r = 0; r < MAX_ROOMS; r++) {
                    if (rooms[r].position.x == x && rooms[r].position.y == y) {
                        printf("R");
                        isRoom = 1;
                        break;
                    }
                }
                if (!isRoom) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.position.x + dx;
    int newY = player.position.y + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        player.position.x = newX;
        player.position.y = newY;
    }
}

void checkRoom() {
    for (int r = 0; r < MAX_ROOMS; r++) {
        if (rooms[r].position.x == player.position.x && rooms[r].position.y == player.position.y) {
            printf("\nYou found a room with loot value: %d\n", rooms[r].loot);
            player.health += rooms[r].loot; // Gaining health equivalent to loot
            rooms[r].loot = 0; // Room is already looted
            return;
        }
    }
    printf("\nThere is nothing here...\n");
}

void gameLoop() {
    char command;
    while (1) {
        drawMap();
        printf("Health: %d\n", player.health);
        printf("Commands: (W) Up, (S) Down, (A) Left, (D) Right, (Q) Quit\n");
        printf("Enter your command: ");
        command = getchar(); getchar(); // To capture the newline
        switch (command) {
            case 'W':
            case 'w':
                movePlayer(0, -1);
                break;
            case 'S':
            case 's':
                movePlayer(0, 1);
                break;
            case 'A':
            case 'a':
                movePlayer(-1, 0);
                break;
            case 'D':
            case 'd':
                movePlayer(1, 0);
                break;
            case 'Q':
            case 'q':
                printf("Quitting game...\n");
                return;
            default:
                printf("Invalid command!\n");
                break;
        }
        checkRoom();
    }
}

int main() {
    initPlayer();
    generateRooms();
    gameLoop();
    return 0;
}