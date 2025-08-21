//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define MAX_ENEMIES 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Enemy;

typedef struct {
    Position pos;
} Player;

typedef struct {
    int x, y, width, height;
} Room;

Room rooms[NUM_ROOMS];
Enemy enemies[MAX_ENEMIES];
Player player;
int enemy_count = 0;

void init_player() {
    player.pos.x = 1;
    player.pos.y = 1;
}

void generate_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        rooms[i].height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        rooms[i].x = rand() % (WIDTH - rooms[i].width - 1) + 1;
        rooms[i].y = rand() % (HEIGHT - rooms[i].height - 1) + 1;

        for (int j = 0; j < i; j++) {
            while (rooms[i].x < rooms[j].x + rooms[j].width &&
                   rooms[i].x + rooms[i].width > rooms[j].x &&
                   rooms[i].y < rooms[j].y + rooms[j].height &&
                   rooms[i].y + rooms[i].height > rooms[j].y) {
                rooms[i].x = rand() % (WIDTH - rooms[i].width - 1) + 1;
                rooms[i].y = rand() % (HEIGHT - rooms[i].height - 1) + 1;
            }
        }
    }
}

void place_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        int room_index = rand() % NUM_ROOMS;
        enemies[i].pos.x = rand() % (rooms[room_index].width) + rooms[room_index].x;
        enemies[i].pos.y = rand() % (rooms[room_index].height) + rooms[room_index].y;
        enemies[i].alive = 1;
        enemy_count++;
    }
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int is_drawn = 0;
            for (int r = 0; r < NUM_ROOMS; r++) {
                if (x >= rooms[r].x && x < rooms[r].x + rooms[r].width &&
                    y >= rooms[r].y && y < rooms[r].y + rooms[r].height) {
                    printf(".");
                    is_drawn = 1;
                    break;
                }
            }
            if (!is_drawn) {
                for (int e = 0; e < enemy_count; e++) {
                    if (enemies[e].alive && enemies[e].pos.x == x && enemies[e].pos.y == y) {
                        printf("E");
                        is_drawn = 1;
                        break;
                    }
                }
            }
            if (!is_drawn) {
                if (player.pos.x == x && player.pos.y == y) {
                    printf("P");
                } else {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void move_player(char direction) {
    int new_x = player.pos.x;
    int new_y = player.pos.y;

    switch (direction) {
        case 'w': new_y--; break;
        case 'a': new_x--; break;
        case 's': new_y++; break;
        case 'd': new_x++; break;
    }

    // Check if new position is valid
    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        player.pos.x = new_x;
        player.pos.y = new_y;
    }
}

void update_enemies() {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive) {
            // Simple AI that chases the player
            if (enemies[i].pos.x < player.pos.x) {
                enemies[i].pos.x++;
            } else if (enemies[i].pos.x > player.pos.x) {
                enemies[i].pos.x--;
            }
            if (enemies[i].pos.y < player.pos.y) {
                enemies[i].pos.y++;
            } else if (enemies[i].pos.y > player.pos.y) {
                enemies[i].pos.y--;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_player();
    generate_rooms();
    place_enemies();

    char input;
    while (1) {
        system("clear");
        draw_map();
        printf("Move (w/a/s/d) or 'q' to quit: ");
        scanf(" %c", &input);
        
        if (input == 'q') break;
        move_player(input);
        update_enemies();
    }
    
    return 0;
}