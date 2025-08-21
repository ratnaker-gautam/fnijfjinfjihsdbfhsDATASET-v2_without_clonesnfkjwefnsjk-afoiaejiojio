//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 4
#define INITIAL_SCORE 0

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char icon;
} Ghost;

typedef struct {
    Position pos;
    int score;
} Player;

char maze[HEIGHT][WIDTH + 1] = {
    "####################",
    "#........##.......#",
    "#.####..#..####...#",
    "#.####..........#.#",
    "#...#########....#.#",
    "#.####....####....#",
    "#........#..####..#",
    "####.#.#####......#",
    "#........##.#..###",
    "####################"
};

Player player;
Ghost ghosts[GHOST_COUNT];

void setup_game() {
    player.pos.x = 1;
    player.pos.y = 1;
    player.score = INITIAL_SCORE;

    ghosts[0].pos.x = 15;
    ghosts[0].pos.y = 1;
    ghosts[0].icon = 'G';

    ghosts[1].pos.x = 1;
    ghosts[1].pos.y = 8;
    ghosts[1].icon = 'G';

    ghosts[2].pos.x = 10;
    ghosts[2].pos.y = 5;
    ghosts[2].icon = 'G';

    ghosts[3].pos.x = 5;
    ghosts[3].pos.y = 3;
    ghosts[3].icon = 'G';
}

void clear_screen() {
    printf("\033[H\033[J");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int answered;
  
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    answered = read(STDIN_FILENO, &ch, 1);
  
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(answered != -1) {
        return ch;
    }
  
    return 0;  // No key was pressed
}

void draw_game() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.pos.x && y == player.pos.y) {
                printf("P");
            } else {
                int ghost_drawn = 0;
                for (int g = 0; g < GHOST_COUNT; g++) {
                    if (ghosts[g].pos.x == x && ghosts[g].pos.y == y) {
                        printf("%c", ghosts[g].icon);
                        ghost_drawn = 1;
                        break;
                    }
                }
                if (!ghost_drawn) {
                    printf("%c", maze[y][x]);
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", player.score);
}

void update_ghosts() {
    for (int g = 0; g < GHOST_COUNT; g++) {
        if (player.pos.x == ghosts[g].pos.x && player.pos.y == ghosts[g].pos.y) {
            printf("Game Over! Final Score: %d\n", player.score);
            exit(0);
        }

        // Move ghosts randomly for simplicity
        int direction = rand() % 4;
        ghosts[g].pos.x += (direction == 0) ? 1 : (direction == 1) ? -1 : 0;
        ghosts[g].pos.y += (direction == 2) ? 1 : (direction == 3) ? -1 : 0;

        // Keep ghosts within the maze boundaries
        if (ghosts[g].pos.x < 1) ghosts[g].pos.x = 1;
        if (ghosts[g].pos.x >= WIDTH - 1) ghosts[g].pos.x = WIDTH - 1;
        if (ghosts[g].pos.y < 1) ghosts[g].pos.y = 1;
        if (ghosts[g].pos.y >= HEIGHT - 1) ghosts[g].pos.y = HEIGHT - 1;
    }
}

void move_player(char direction) {
    Position old_pos = player.pos;

    if (direction == 'w') player.pos.y--;    // Move up
    else if (direction == 's') player.pos.y++; // Move down
    else if (direction == 'a') player.pos.x--; // Move left
    else if (direction == 'd') player.pos.x++; // Move right

    // Check for walls
    if (maze[player.pos.y][player.pos.x] == '#') {
        player.pos = old_pos; // Reset position if it hits a wall
    } else {
        player.score++; // Increase score for moving
    }
}

int main() {
    srand(time(NULL));
    setup_game();

    while (1) {
        draw_game();
        if (kbhit()) {
            char ch = kbhit();
            move_player(ch);
        }
        update_ghosts();
        usleep(200000); // Control the game speed
    }
    return 0;
}