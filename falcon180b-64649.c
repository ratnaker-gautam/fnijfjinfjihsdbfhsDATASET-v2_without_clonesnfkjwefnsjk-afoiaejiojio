//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>

#define SIZE 1000
#define GRAVITY 1
#define MAX_SPEED 10

typedef struct {
    int x,y,vx,vy;
} Particle;

void init_particle(Particle *p) {
    p->x = rand() % SIZE;
    p->y = rand() % SIZE;
    p->vx = (rand() % (MAX_SPEED*2)) - MAX_SPEED;
    p->vy = (rand() % (MAX_SPEED*2)) - MAX_SPEED;
}

void move_particle(Particle *p) {
    p->x += p->vx;
    p->y += p->vy;

    if(p->x < 0) {
        p->x = SIZE;
    } else if(p->x > SIZE) {
        p->x = 0;
    }

    if(p->y < 0) {
        p->y = SIZE;
    } else if(p->y > SIZE) {
        p->y = 0;
    }
}

void gravity(Particle *p) {
    p->vy += GRAVITY;
}

int main() {
    srand(time(NULL));

    Particle particles[5000];

    for(int i=0;i<5000;i++) {
        init_particle(&particles[i]);
    }

    while(1) {
        for(int i=0;i<5000;i++) {
            move_particle(&particles[i]);
            gravity(&particles[i]);
        }
    }

    return 0;
}