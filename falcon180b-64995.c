//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: romantic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define TRUE 1
#define FALSE 0
#define MAX 100

// Define structure for each light
typedef struct{
    char name[20];
    int status;
    int brightness;
} light;

// Function to initialize lights
void initLights(light lights[]){
    int i;
    for(i=0;i<MAX;i++){
        lights[i].status = FALSE;
        lights[i].brightness = 0;
    }
}

// Function to turn on/off lights
void controlLights(light lights[], char operation[], int value){
    int i,j;
    for(i=0;i<MAX;i++){
        if(strcmp(lights[i].name,operation)==0){
            if(value==1){
                lights[i].status = TRUE;
                lights[i].brightness = value;
            }
            else{
                lights[i].status = FALSE;
            }
        }
    }
}

// Function to change brightness of lights
void setBrightness(light lights[], char operation[], int value){
    int i,j;
    for(i=0;i<MAX;i++){
        if(strcmp(lights[i].name,operation)==0){
            lights[i].brightness = value;
        }
    }
}

// Function to print status of lights
void printStatus(light lights[]){
    int i;
    for(i=0;i<MAX;i++){
        if(lights[i].status==TRUE){
            printf("%s is on with brightness %d\n",lights[i].name,lights[i].brightness);
        }
        else{
            printf("%s is off\n",lights[i].name);
        }
    }
}

int main(){
    light lights[MAX];
    initLights(lights);
    controlLights(lights,"bedroom light",1);
    controlLights(lights,"living room light",1);
    setBrightness(lights,"bedroom light",50);
    setBrightness(lights,"living room light",30);
    printStatus(lights);
    return 0;
}