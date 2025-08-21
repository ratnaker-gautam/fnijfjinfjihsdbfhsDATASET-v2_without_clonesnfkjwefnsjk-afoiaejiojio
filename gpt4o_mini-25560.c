//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLUMNS 10

char screen[HEIGHT][WIDTH];
int paddle_pos;
int ball_x, ball_y;
int ball_dx = 1, ball_dy = 1;
int bricks[BRICK_ROWS][BRICK_COLUMNS];

struct termios original;

void setup_terminal() {
    tcgetattr(STDIN_FILENO, &original);
    struct termios new = original;
    new.c_lflag &= ~(ICANON | ECHO);
    new.c_cc[VMIN] = 1;
    new.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &new);
}

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_screen() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
    fflush(stdout);
}

void initialize_game() {
    paddle_pos = (WIDTH - PADDLE_WIDTH) / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;

    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j] = 1; // All bricks are present
        }
    }

    // Create empty screen area
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
}

void update_screen() {
    // Clear previous screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle_pos + i < WIDTH) {
            screen[HEIGHT - 1][paddle_pos + i] = '=';
        }
    }

    // Draw ball
    screen[ball_y][ball_x] = 'o';

    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            if (bricks[i][j]) {
                screen[i + 1][j * 4 + 1] = '#'; // A brick occupies 3 spaces
            }
        }
    }

    draw_screen();
}

int kbhit() {
    struct termios oldt, newt;
    int oldfiledes;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldfiledes = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldfiledes | O_NONBLOCK);
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldfiledes);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void process_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && paddle_pos > 0) {
            paddle_pos--;
        } 
        else if (ch == 'd' && paddle_pos < WIDTH - PADDLE_WIDTH) {
            paddle_pos++;
        } 
        else if (ch == 'q') {
            exit(0); // Quit game
        }
    }
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx = -ball_dx; // Bounce off walls
    }
    if (ball_y <= 0) {
        ball_dy = -ball_dy; // Bounce off top
    } 
    if (ball_y >= HEIGHT - 1) {
        printf("Game Over! Ball fell down.\n");
        exit(0);
    }

    // Check for paddle collision
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
        ball_dy = -ball_dy; // Bounce off paddle
    }

    // Check for brick collision
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            if (bricks[i][j] && ball_x == (j * 4 + 1) && ball_y == (i + 1)) {
                bricks[i][j] = 0; // Brick destroyed
                ball_dy = -ball_dy; // Bounce off brick
            }
        }
    }
}

int main() {
    setup_terminal();
    atexit(reset_terminal);
    initialize_game();

    while (1) {
        process_input();
        update_ball();
        update_screen();
        usleep(100000); // Delay for a smoother game
    }

    return 0;
}