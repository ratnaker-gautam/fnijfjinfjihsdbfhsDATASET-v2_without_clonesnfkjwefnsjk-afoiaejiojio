//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

char ball = 'O', paddle = '|', ai_paddle = '|', empty_space = ' ';
int ball_pos_x = WIDTH / 2, ball_pos_y = HEIGHT / 2;
int ball_dir_x = 1, ball_dir_y = 1;
int player_paddle_pos = HEIGHT / 2 - 1, ai_paddle_pos;
int score = 0, ai_score = 0;

void setup() {
    system("clear");
    srand(time(NULL));
}

void draw() {
    printf("\x1b[H\x1b[J");  // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball_pos_y && j == ball_pos_x) 
                putchar(ball);
            else if (i >= player_paddle_pos && i < player_paddle_pos + 3 && j == 1) 
                putchar(paddle);
            else if (i >= ai_paddle_pos && i < ai_paddle_pos + 3 && j == WIDTH - 2) 
                putchar(ai_paddle);
            else
                putchar(empty_space);
        }
        putchar('\n');
    }
    printf("Score: %d | AI Score: %d\n", score, ai_score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    if (read(STDIN_FILENO, &ch, 1) != -1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void update_ball() {
    ball_pos_x += ball_dir_x;
    ball_pos_y += ball_dir_y;

    // Bounce off walls
    if (ball_pos_y <= 0 || ball_pos_y >= HEIGHT - 1) 
        ball_dir_y = -ball_dir_y;

    // Player paddle collision
    if (ball_pos_x == 2 && ball_pos_y >= player_paddle_pos && ball_pos_y < player_paddle_pos + 3) 
        ball_dir_x = -ball_dir_x;
    else if (ball_pos_x == WIDTH - 3 && ball_pos_y >= ai_paddle_pos && ball_pos_y < ai_paddle_pos + 3) {
        ball_dir_x = -ball_dir_x;
        score++;
    }

    // Reset if ball goes out of bounds
    if (ball_pos_x < 0) {
        ai_score++;
        ball_pos_x = WIDTH / 2;
        ball_pos_y = HEIGHT / 2;
        ball_dir_x = 1;
    } else if (ball_pos_x > WIDTH - 1) {
        score++;
        ball_pos_x = WIDTH / 2;
        ball_pos_y = HEIGHT / 2;
        ball_dir_x = -1;
    }
}

void update_ai() {
    if (ball_pos_y < ai_paddle_pos) 
        ai_paddle_pos--;
    else if (ball_pos_y > ai_paddle_pos + 2) 
        ai_paddle_pos++;
    if (ai_paddle_pos < 0) ai_paddle_pos = 0;
    if (ai_paddle_pos > HEIGHT - 3) ai_paddle_pos = HEIGHT - 3;
}

void control_player(int key) {
    if (key == 'w' && player_paddle_pos > 0) 
        player_paddle_pos--;
    else if (key == 's' && player_paddle_pos < HEIGHT - 3) 
        player_paddle_pos++;
}

int main() {
    setup();
    while (1) {
        draw();
        update_ball();
        update_ai();

        if (kbhit()) {
            int key = kbhit();
            control_player(key);
            if (key == 'q') break;  // Quit the game
        }
        usleep(100000);  // Control frame rate
    }
    return 0;
}