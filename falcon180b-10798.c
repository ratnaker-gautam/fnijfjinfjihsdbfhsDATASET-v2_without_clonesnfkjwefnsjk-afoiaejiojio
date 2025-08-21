//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 //size of the weather map
#define ROWS 10 //number of rows in the weather map
#define COLS 10 //number of columns in the weather map

int weatherMap[ROWS][COLS]; //the weather map

void initializeWeatherMap() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            weatherMap[i][j] = rand() % 4; //initialize the weather map with random values between 0 and 3
        }
    }
}

void printWeatherMap() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            printf("%d ", weatherMap[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); //seed the random number generator with the current time
    initializeWeatherMap(); //initialize the weather map
    int userChoice;

    do {
        printf("Current weather map:\n");
        printWeatherMap();
        printf("Enter your choice:\n1. Change weather at a specific location\n2. Change weather in a specific area\n3. Change weather randomly\n4. Exit\n");
        scanf("%d", &userChoice);

        switch(userChoice) {
            case 1:
                printf("Enter the location (row and column): ");
                int row, col;
                scanf("%d %d", &row, &col);
                if(row >= 0 && row < ROWS && col >= 0 && col < COLS) {
                    printf("Enter the new weather (0-3): ");
                    int newWeather;
                    scanf("%d", &newWeather);
                    weatherMap[row][col] = newWeather;
                } else {
                    printf("Invalid location.\n");
                }
                break;
            case 2:
                printf("Enter the area (row and column of top-left cell and row and column of bottom-right cell): ");
                int topRow, topCol, bottomRow, bottomCol;
                scanf("%d %d %d %d", &topRow, &topCol, &bottomRow, &bottomCol);
                if(topRow >= 0 && topRow < ROWS && topCol >= 0 && topCol < COLS && bottomRow >= 0 && bottomRow < ROWS && bottomCol >= 0 && bottomCol < COLS) {
                    for(int i=topRow; i<=bottomRow; i++) {
                        for(int j=topCol; j<=bottomCol; j++) {
                            printf("Enter the new weather (0-3): ");
                            int newWeather;
                            scanf("%d", &newWeather);
                            weatherMap[i][j] = newWeather;
                        }
                    }
                } else {
                    printf("Invalid area.\n");
                }
                break;
            case 3:
                for(int i=0; i<ROWS; i++) {
                    for(int j=0; j<COLS; j++) {
                        printf("Enter the new weather (0-3): ");
                        int newWeather;
                        scanf("%d", &newWeather);
                        weatherMap[i][j] = newWeather;
                    }
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while(userChoice!= 4);

    return 0;
}