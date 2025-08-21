//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define LIGHT_CHANGE_DELAY 5

// Function to display the current light color
void display_light_color(int light_color) {
    switch(light_color) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
        default:
            printf("Invalid light color\n");
            break;
    }
}

// Function to change the light color
void change_light_color(int* current_light_color) {
    int next_light_color;

    // Change from red to green
    if(*current_light_color == RED_LIGHT) {
        next_light_color = YELLOW_LIGHT;
    }
    // Change from yellow to green
    else if(*current_light_color == YELLOW_LIGHT) {
        next_light_color = GREEN_LIGHT;
    }
    // Change from green to red
    else if(*current_light_color == GREEN_LIGHT) {
        next_light_color = RED_LIGHT;
    }
    // Invalid light color
    else {
        next_light_color = RED_LIGHT;
    }

    *current_light_color = next_light_color;
}

// Function to simulate the light change delay
void light_change_delay() {
    int i;
    for(i=0; i<LIGHT_CHANGE_DELAY; i++) {
        printf("Light changing...\n");
        sleep(1);
    }
}

int main() {
    int current_light_color = RED_LIGHT;

    // Infinite loop to continuously change the light color
    while(1) {
        display_light_color(current_light_color);
        light_change_delay();
        change_light_color(&current_light_color);
    }

    return 0;
}