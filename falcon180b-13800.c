//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mind-bending
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>

#define WIDTH 80
#define HEIGHT 25
#define DROPS 500

int weather[HEIGHT][WIDTH];
int drops[DROPS][3];
int num_drops = 0;
int max_drops = DROPS;

void init() {
    srand(time(NULL));
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            weather[i][j] = rand()%255;
        }
    }
    for(int i=0;i<DROPS;i++) {
        drops[i][0] = rand()%WIDTH;
        drops[i][1] = -10;
        drops[i][2] = rand()%6+1;
    }
}

void draw() {
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            printf("\x1b[38;5;%dm ",weather[i][j]);
        }
        printf("\n");
    }
}

void update() {
    for(int i=0;i<num_drops;i++) {
        drops[i][1]++;
        if(drops[i][1]>HEIGHT) {
            drops[i][1] = -10;
        }
    }
    for(int i=0;i<WIDTH;i++) {
        weather[drops[num_drops][1]][i] = drops[num_drops][0];
    }
    num_drops++;
    if(num_drops >= max_drops) {
        num_drops = 0;
    }
}

int main() {
    init();
    while(1) {
        draw();
        update();
        usleep(17000);
    }
    return 0;
}