//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time intervals for each color
#define RED_TIME 20
#define YELLOW_TIME 5
#define GREEN_TIME 30

// Define the maximum number of cycles before changing the color
#define MAX_CYCLES 10

// Define the color states
enum color_state {
    RED,
    YELLOW,
    GREEN
};

// Define the current color state
enum color_state current_color = RED;

// Define the number of cycles for the current color
int cycles = 0;

// Function to print the current color
void print_color() {
    switch(current_color) {
        case RED:
            printf("Red\n");
            break;
        case YELLOW:
            printf("Yellow\n");
            break;
        case GREEN:
            printf("Green\n");
            break;
    }
}

// Function to change the color
void change_color() {
    if(current_color == RED) {
        current_color = YELLOW;
    } else if(current_color == YELLOW) {
        current_color = GREEN;
    } else {
        current_color = RED;
    }
    cycles = 0;
}

// Function to simulate the traffic light
void simulate_traffic_light() {
    int i = 0;
    while(1) {
        print_color();
        switch(current_color) {
            case RED:
                printf("Stop!\n");
                break;
            case YELLOW:
                printf("Slow down!\n");
                break;
            case GREEN:
                printf("Go!\n");
                break;
        }
        for(i = 0; i < MAX_CYCLES; i++) {
            if(current_color == RED) {
                if(++cycles == RED_TIME) {
                    change_color();
                }
            } else if(current_color == YELLOW) {
                if(++cycles == YELLOW_TIME) {
                    change_color();
                }
            } else {
                if(++cycles == GREEN_TIME) {
                    change_color();
                }
            }
            sleep(1);
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    int rand_color = rand() % 3;
    if(rand_color == 0) {
        current_color = RED;
    } else if(rand_color == 1) {
        current_color = YELLOW;
    } else {
        current_color = GREEN;
    }
    simulate_traffic_light();
    return 0;
}