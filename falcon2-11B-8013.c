//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <GL/glut.h>

#define WIDTH 400
#define HEIGHT 300
#define BALL_RADIUS 10
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 60
#define PADDLE_SPEED 5
#define BALL_SPEED 5

typedef struct{
    float x;
    float y;
}Vector2;

struct Paddle{
    Vector2 pos;
    int speed;
};

struct Ball{
    Vector2 pos;
    float radius;
    int speed;
};

void initPaddle(struct Paddle* paddle){
    paddle->pos.x = WIDTH/2;
    paddle->pos.y = HEIGHT - PADDLE_HEIGHT/2;
    paddle->speed = 0;
}

void drawPaddle(struct Paddle* paddle){
    glColor3f(1,1,1);
    glBegin(GL_QUADS);
        glVertex2f(paddle->pos.x, paddle->pos.y + PADDLE_HEIGHT/2);
        glVertex2f(paddle->pos.x, paddle->pos.y - PADDLE_HEIGHT/2);
        glVertex2f(paddle->pos.x + PADDLE_WIDTH, paddle->pos.y - PADDLE_HEIGHT/2);
        glVertex2f(paddle->pos.x + PADDLE_WIDTH, paddle->pos.y + PADDLE_HEIGHT/2);
    glEnd();
}

void initBall(struct Ball* ball){
    srand(time(NULL));
    ball->pos.x = rand() % (WIDTH - BALL_RADIUS) + BALL_RADIUS;
    ball->pos.y = rand() % (HEIGHT - BALL_RADIUS) + BALL_RADIUS;
    ball->radius = BALL_RADIUS;
    ball->speed = BALL_SPEED;
}

void drawBall(struct Ball* ball){
    glColor3f(0,0,0);
    glBegin(GL_QUADS);
        glVertex2f(ball->pos.x, ball->pos.y);
        glVertex2f(ball->pos.x - ball->radius, ball->pos.y);
        glVertex2f(ball->pos.x - ball->radius, ball->pos.y - ball->radius);
        glVertex2f(ball->pos.x, ball->pos.y - ball->radius);
    glEnd();
}

void updateBall(struct Ball* ball){
    ball->pos.x += ball->speed * cos(ball->pos.y);
    ball->pos.y += ball->speed * sin(ball->pos.y);
}

void handlePaddleMovement(struct Paddle* paddle, int direction){
    if(direction == GLUT_DOWN){
        paddle->speed = -PADDLE_SPEED;
    }
    else if(direction == GLUT_UP){
        paddle->speed = PADDLE_SPEED;
    }
}

void updatePaddle(struct Paddle* paddle){
    paddle->pos.y += paddle->speed;
    if(paddle->pos.y < 0){
        paddle->pos.y = 0;
    }
    else if(paddle->pos.y > HEIGHT - PADDLE_HEIGHT){
        paddle->pos.y = HEIGHT - PADDLE_HEIGHT;
    }
}

void drawText(char* text){
    glColor3f(1,1,1);
    glRasterPos2f(20, 20);
    printf("%s", text);
}

int main(int argc, char** argv){
    srand(time(NULL));
    struct Paddle paddle;
    struct Ball ball;
    initPaddle(&paddle);
    initBall(&ball);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Breakout Game Clone");
    glClearColor(0,0,0,0);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    while(1){
        updateBall(&ball);
        updatePaddle(&paddle);
        handlePaddleMovement(&paddle, (ball.pos.y - paddle.pos.y) > 0);
        drawBall(&ball);
        drawPaddle(&paddle);
        glutPostRedisplay();
    }

    return 0;
}