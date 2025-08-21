//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_LIGHTS 4

int main() {
    int light_states[NUM_LIGHTS] = {RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT, PEDESTRIAN_LIGHT};
    int current_light = 0;
    int num_cars = 0;
    int num_pedestrians = 0;
    int car_arrival_rate = 5;
    int pedestrian_arrival_rate = 10;
    int car_departure_rate = 3;
    int pedestrian_departure_rate = 7;
    int car_wait_time = 0;
    int pedestrian_wait_time = 0;
    int total_wait_time = 0;
    int max_wait_time = 0;
    int min_wait_time = 999;
    int avg_wait_time = 0;
    
    srand(time(NULL));
    
    while(1) {
        if(current_light == RED_LIGHT) {
            printf("Traffic light is red.\n");
            num_cars++;
            num_pedestrians++;
            car_wait_time++;
            pedestrian_wait_time++;
            total_wait_time++;
            
            if(car_wait_time > max_wait_time) {
                max_wait_time = car_wait_time;
            }
            
            if(car_wait_time < min_wait_time) {
                min_wait_time = car_wait_time;
            }
            
            avg_wait_time = total_wait_time / (num_cars + num_pedestrians);
            
            if(rand() % 100 < car_arrival_rate) {
                printf("A car has arrived.\n");
                num_cars++;
                car_wait_time = 0;
            }
            
            if(rand() % 100 < pedestrian_arrival_rate) {
                printf("A pedestrian has arrived.\n");
                num_pedestrians++;
                pedestrian_wait_time = 0;
            }
            
            if(car_departure_rate > 0 && num_cars > 0) {
                printf("A car has departed.\n");
                num_cars--;
            }
            
            if(pedestrian_departure_rate > 0 && num_pedestrians > 0) {
                printf("A pedestrian has departed.\n");
                num_pedestrians--;
            }
            
            if(num_cars == 0 && num_pedestrians == 0) {
                current_light++;
                if(current_light == NUM_LIGHTS) {
                    current_light = 0;
                }
                printf("Traffic light has changed to %d.\n", current_light);
                car_wait_time = 0;
                pedestrian_wait_time = 0;
            }
        } else if(current_light == YELLOW_LIGHT) {
            printf("Traffic light is yellow.\n");
        } else if(current_light == GREEN_LIGHT) {
            printf("Traffic light is green.\n");
        } else if(current_light == PEDESTRIAN_LIGHT) {
            printf("Traffic light is for pedestrians.\n");
        }
        
        sleep(1);
    }
    
    return 0;
}