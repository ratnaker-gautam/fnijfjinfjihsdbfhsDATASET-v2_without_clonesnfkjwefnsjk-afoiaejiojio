//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: recursive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//structure of remote control vehicle
struct vehicle{
    int speed;
    int direction;
};

//function to move the vehicle
void move(struct vehicle* v){
    int x = v->speed;
    int y = v->direction;
    printf("Vehicle is moving at %d km/h in %d direction\n",x,y);
}

//function to turn the vehicle
void turn(struct vehicle* v, int d){
    v->direction += d;
    printf("Vehicle turned %d degrees\n",d);
}

//function to accelerate the vehicle
void accelerate(struct vehicle* v, int a){
    v->speed += a;
    printf("Vehicle accelerated by %d km/h\n",a);
}

//function to decelerate the vehicle
void decelerate(struct vehicle* v, int d){
    v->speed -= d;
    printf("Vehicle decelerated by %d km/h\n",d);
}

//function to stop the vehicle
void stop(struct vehicle* v){
    v->speed = 0;
    printf("Vehicle stopped\n");
}

//recursive function to simulate the remote control vehicle
void simulate(struct vehicle* v, int choice, int* flag){
    int speed = v->speed;
    int direction = v->direction;
    if(speed > 0){
        move(v);
        if(*flag == 1){
            printf("Press 1 to accelerate\n");
            printf("Press 2 to decelerate\n");
            printf("Press 3 to turn left\n");
            printf("Press 4 to turn right\n");
            printf("Press 5 to stop\n");
            scanf("%d",&choice);
            switch(choice){
                case 1:
                    accelerate(v,5);
                    break;
                case 2:
                    decelerate(v,5);
                    break;
                case 3:
                    turn(v,-10);
                    break;
                case 4:
                    turn(v,10);
                    break;
                case 5:
                    *flag = 0;
                    break;
                default:
                    printf("Invalid choice\n");
                    break;
            }
        }
        else{
            simulate(v,0,flag);
        }
    }
}

int main(){
    struct vehicle v;
    int choice, flag = 1;
    v.speed = 0;
    v.direction = 0;
    simulate(&v,0,&flag);
    return 0;
}