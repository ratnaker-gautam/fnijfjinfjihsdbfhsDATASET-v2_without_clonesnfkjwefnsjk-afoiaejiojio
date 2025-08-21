//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

void surreal_gps_navigation() {
    srand(time(NULL));
    int user_location_x = rand() % 100;
    int user_location_y = rand() % 100;
    int user_destination_x = rand() % 100;
    int user_destination_y = rand() % 100;
    int current_x = 0;
    int current_y = 0;

    printf("Welcome to the surreal GPS navigation system!\n");
    printf("You are currently located at (%d, %d)\n", user_location_x, user_location_y);
    printf("Your destination is (%d, %d)\n", user_destination_x, user_destination_y);

    while (current_x!= user_destination_x || current_y!= user_destination_y) {
        printf("You are currently at (%d, %d)\n", current_x, current_y);
        int direction = rand() % 4;
        switch (direction) {
            case 0:
                current_x--;
                current_y--;
                break;
            case 1:
                current_x++;
                current_y--;
                break;
            case 2:
                current_x--;
                current_y++;
                break;
            case 3:
                current_x++;
                current_y++;
                break;
            default:
                break;
        }
        if (current_x < 0 || current_x >= 100 || current_y < 0 || current_y >= 100) {
            printf("You have fallen off the edge of the surreal world!\n");
            exit(0);
        }
    }

    printf("Congratulations! You have reached your destination at (%d, %d)\n", user_destination_x, user_destination_y);
}

int main() {
    surreal_gps_navigation();
    return 0;
}