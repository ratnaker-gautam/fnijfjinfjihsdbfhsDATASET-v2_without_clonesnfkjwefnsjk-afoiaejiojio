//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_RAINDROPS 5000

typedef struct {
    int x,y;
} Point;

typedef struct {
    Point pos;
    int speed;
} Raindrop;

Raindrop raindrops[MAX_RAINDROPS];
int num_raindrops = 0;

void init_raindrops() {
    srand(time(NULL));
    for(int i=0;i<MAX_RAINDROPS;i++) {
        raindrops[i].pos.x = rand()%WIDTH;
        raindrops[i].pos.y = -10;
        raindrops[i].speed = rand()%5+1;
        num_raindrops++;
    }
}

void draw_raindrop(Raindrop r) {
    int x = r.pos.x;
    int y = r.pos.y;
    if(y >= HEIGHT) {
        y = -10;
        x = rand()%WIDTH;
    }
    printf("\033[H\033[2J");
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            if(i == y && j == x) {
                printf("\033[1;34m*\033[0m");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_weather(int weather) {
    switch(weather) {
        case 0:
            printf("Sunny\n");
            break;
        case 1:
            printf("Cloudy\n");
            break;
        case 2:
            printf("Rainy\n");
            break;
        default:
            printf("Invalid weather\n");
            break;
    }
}

int main() {
    init_raindrops();
    int weather = 0;
    while(1) {
        system("clear");
        printf("Current weather: ");
        draw_weather(weather);
        for(int i=0;i<num_raindrops;i++) {
            draw_raindrop(raindrops[i]);
        }
        printf("\nPress 1 for sunny, 2 for cloudy, 3 for rainy, or any other key to continue\n");
        char choice;
        scanf("%c",&choice);
        if(choice >= '1' && choice <= '3') {
            weather = choice-'0';
        }
    }
    return 0;
}