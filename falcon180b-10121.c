//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DAY 24
#define NIGHT 12
#define RAINY 3
#define CLOUDY 2
#define SUNNY 1

// Function to print the weather
void print_weather(int day_night, int weather){
    if(day_night == DAY){
        if(weather == SUNNY){
            printf("The sun is shining in the clear blue sky.\n");
        }
        else if(weather == CLOUDY){
            printf("The sky is covered with clouds.\n");
        }
        else{
            printf("It's raining outside.\n");
        }
    }
    else{
        if(weather == SUNNY){
            printf("The moon and stars are visible in the clear night sky.\n");
        }
        else if(weather == CLOUDY){
            printf("The sky is covered with clouds.\n");
        }
        else{
            printf("It's raining outside.\n");
        }
    }
}

int main(){
    srand(time(0));
    int weather[SIZE][2];
    int i, j;

    // Initialize the weather for each day and night
    for(i = 0; i < SIZE; i++){
        weather[i][0] = rand() % 3;
        weather[i][1] = rand() % 3;
    }

    // Print the weather for each day and night
    for(i = 0; i < SIZE; i++){
        for(j = 0; j < 2; j++){
            print_weather(j, weather[i][j]);
        }
    }

    return 0;
}