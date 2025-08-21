//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define NUM_ALIENS 5

char board[HEIGHT][WIDTH];
int player_pos = WIDTH / 2;
int score = 0;
int alien_pos[NUM_ALIENS];
int game_over = 0;

void setup() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            board[i][j] = ' ';

    for (int i = 0; i < NUM_ALIENS; i++)
        alien_pos[i] = rand() % (WIDTH - 2) + 1; // Random initial position
    
    srand(time(0));
}

void draw() {
    system("clear");
    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player_pos)
                printf("^");
            else if (i == 0 && j == alien_pos[0])
                printf("A");
            else if (i == 0 && j == alien_pos[1])
                printf("A");
            else if (i == 0 && j == alien_pos[2])
                printf("A");
            else if (i == 0 && j == alien_pos[3])
                printf("A");
            else if (i == 0 && j == alien_pos[4])
                printf("A");
            else
                printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void input() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player_pos > 0)
            player_pos--;
        else if (ch == 'd' && player_pos < WIDTH - 1)
            player_pos++;
        else if (ch == 'q')
            game_over = 1;
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_aliens() {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (alien_pos[i] == player_pos) {
            game_over = 1;
            return;
        }
        alien_pos[i] = (alien_pos[i] + 1) % WIDTH; // Move alien right
    }
}

int main() {
    setup();
    
    while (!game_over) {
        draw();
        input();
        move_aliens();
        usleep(200000); // sleep for 200 milliseconds
    }
    
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}