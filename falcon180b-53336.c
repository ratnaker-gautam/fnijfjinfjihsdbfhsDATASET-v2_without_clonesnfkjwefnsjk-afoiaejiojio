//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: synchronous
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//Define the vehicle speed and the road length
#define SPEED 10
#define ROAD_LENGTH 50

int main() {

    int i,j,k,l,n,count=0;
    int road[ROAD_LENGTH];
    int front[ROAD_LENGTH];
    int back[ROAD_LENGTH];

    //Initialize the road, front and back arrays
    for(i=0;i<ROAD_LENGTH;i++) {
        road[i]=0;
        front[i]=-1;
        back[i]=-1;
    }

    printf("Enter the number of vehicles: ");
    scanf("%d",&n);

    //Generate random positions for the vehicles
    for(i=0;i<n;i++) {
        do {
            k=rand()%ROAD_LENGTH;
        } while(road[k]==1);
        road[k]=1;
        front[k]=-1;
        back[k]=-1;
    }

    //Simulate the traffic flow
    while(1) {

        //Display the current state of the road
        printf("\n");
        for(i=0;i<ROAD_LENGTH;i++) {
            if(road[i]==1)
                printf("V");
            else
                printf(".");
        }
        printf("\n");

        //Move the vehicles
        for(i=0;i<ROAD_LENGTH;i++) {
            if(road[i]==1) {

                //Check if there is a vehicle in front
                if(front[i]!=-1) {
                    j=front[i];
                    while(road[j]==1) {
                        j=front[j];
                    }
                    front[i]=j;
                }

                //Check if there is a vehicle behind
                if(back[i]!=-1) {
                    l=back[i];
                    while(road[l]==1) {
                        l=back[l];
                    }
                    back[l]=-1;
                    back[i]=-1;
                }

                //Move the vehicle
                k=i+SPEED;
                if(k>=ROAD_LENGTH)
                    k=ROAD_LENGTH-1;
                if(road[k]==0) {
                    road[i]=0;
                    road[k]=1;
                    front[k]=i;
                    back[i]=-1;
                    back[k]=-1;
                    count++;
                }
            }
        }

        //Check if all vehicles have reached the end of the road
        if(count==n) {
            printf("\nAll vehicles have reached the end of the road.\n");
            break;
        }

    }

    return 0;
}