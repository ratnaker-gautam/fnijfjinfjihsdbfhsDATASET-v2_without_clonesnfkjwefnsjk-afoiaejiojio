//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: Alan Turing
#define WIDTH 10
#define HEIGHT 10
#define GRAVITY 0.1
#define BALL_RADIUS 1

typedef struct {
    int x, y;
    int dx, dy;
} ball_t;

ball_t balls[WIDTH][HEIGHT];

void update_balls(ball_t *ball) {
    ball->dx += GRAVITY;
    ball->dy += GRAVITY;

    if (ball->x + ball->dx > WIDTH || ball->x + ball->dx < 0) {
        ball->dx = -ball->dx;
    }

    if (ball->y + ball->dy > HEIGHT) {
        ball->dy = -ball->dy;
        ball->y = HEIGHT;
    }
}

void print_balls(ball_t balls[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            ball_t ball = balls[i][j];
            if (ball.x >= 0 && ball.y >= 0 && ball.x < WIDTH && ball.y < HEIGHT) {
                printf("O");
                update_balls(&balls[i][j]);
            } else {
                printf(".");
            }
            if (i == WIDTH - 1 && j == HEIGHT - 1) {
                printf("\n");
            }
        }
    }
}

int main() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            balls[i][j].x = i;
            balls[i][j].y = j;
            balls[i][j].dx = 0;
            balls[i][j].dy = 0;
        }
    }

    int counter = 0;
    while (1) {
        print_balls(balls);
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                update_balls(&balls[i][j]);
            }
        }
        counter++;
        if (counter > 1000) {
            break;
        }
    }

    return 0;
}