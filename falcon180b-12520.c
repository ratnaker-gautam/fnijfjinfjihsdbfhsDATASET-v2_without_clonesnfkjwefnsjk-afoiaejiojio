//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Define the maximum number of drones
#define MAX_DRONES 10

//Define the structure of a drone
typedef struct{
    char name[20]; //Name of the drone
    int x; //X position of the drone
    int y; //Y position of the drone
    int z; //Z position of the drone
}drone;

//Define the array of drones
drone drones[MAX_DRONES];

//Define the number of drones
int num_drones = 0;

//Define the function to add a drone
void add_drone(char* name){
    if(num_drones >= MAX_DRONES){
        printf("Maximum number of drones reached.\n");
        return;
    }
    strcpy(drones[num_drones].name, name);
    num_drones++;
}

//Define the function to remove a drone
void remove_drone(int index){
    if(index >= num_drones || index < 0){
        printf("Invalid drone index.\n");
        return;
    }
    num_drones--;
    for(int i=index;i<num_drones;i++){
        strcpy(drones[i].name, drones[i+1].name);
        drones[i].x = drones[i+1].x;
        drones[i].y = drones[i+1].y;
        drones[i].z = drones[i+1].z;
    }
}

//Define the function to move a drone
void move_drone(int index, int x, int y, int z){
    if(index >= num_drones || index < 0){
        printf("Invalid drone index.\n");
        return;
    }
    drones[index].x = x;
    drones[index].y = y;
    drones[index].z = z;
}

//Define the function to display the drones
void display_drones(){
    printf("Drones:\n");
    for(int i=0;i<num_drones;i++){
        printf("%s (%d,%d,%d)\n", drones[i].name, drones[i].x, drones[i].y, drones[i].z);
    }
}

//Main function
int main(){
    add_drone("Drone 1");
    add_drone("Drone 2");
    display_drones();
    move_drone(0, 10, 20, 30);
    display_drones();
    remove_drone(1);
    display_drones();
    return 0;
}