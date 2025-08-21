//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: shape shifting
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//Defining the size of the grid
#define SIZE 10

//Defining the structure of the cell
typedef struct{
    int temperature;
    int humidity;
    int windSpeed;
}cell;

//Initializing the grid
cell grid[SIZE][SIZE];

//Initializing the boundary conditions
int boundaryCondition(int x, int y){
    if(x==0 || x==SIZE-1 || y==0 || y==SIZE-1){
        return 0;
    }
    else{
        return 1;
    }
}

//Function to calculate the temperature
void calculateTemperature(int x, int y){
    int sum=0;
    for(int i=-1; i<=1; i++){
        for(int j=-1; j<=1; j++){
            if(i!=0 || j!=0){
                sum+=grid[x+i][y+j].temperature;
            }
        }
    }
    grid[x][y].temperature=(sum-4*grid[x][y].temperature)/9;
}

//Function to calculate the humidity
void calculateHumidity(int x, int y){
    int sum=0;
    for(int i=-1; i<=1; i++){
        for(int j=-1; j<=1; j++){
            if(i!=0 || j!=0){
                sum+=grid[x+i][y+j].humidity;
            }
        }
    }
    grid[x][y].humidity=(sum-4*grid[x][y].humidity)/9;
}

//Function to calculate the wind speed
void calculateWindSpeed(int x, int y){
    int sum=0;
    for(int i=-1; i<=1; i++){
        for(int j=-1; j<=1; j++){
            if(i!=0 || j!=0){
                sum+=grid[x+i][y+j].windSpeed;
            }
        }
    }
    grid[x][y].windSpeed=(sum-4*grid[x][y].windSpeed)/9;
}

//Function to update the grid
void updateGrid(){
    for(int i=0; i<SIZE; i++){
        for(int j=0; j<SIZE; j++){
            if(boundaryCondition(i, j)){
                calculateTemperature(i, j);
                calculateHumidity(i, j);
                calculateWindSpeed(i, j);
            }
        }
    }
}

//Main function
int main(){
    srand(time(NULL));
    for(int i=0; i<SIZE; i++){
        for(int j=0; j<SIZE; j++){
            grid[i][j].temperature=rand()%26+20;
            grid[i][j].humidity=rand()%51+20;
            grid[i][j].windSpeed=rand()%6+1;
        }
    }
    for(int i=0; i<1000; i++){
        updateGrid();
        for(int j=0; j<SIZE; j++){
            for(int k=0; k<SIZE; k++){
                printf("%d ", grid[j][k].temperature);
            }
            printf("\n");
        }
        printf("\n");
    }
    return 0;
}