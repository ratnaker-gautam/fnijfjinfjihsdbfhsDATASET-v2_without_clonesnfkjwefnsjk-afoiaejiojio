//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: medieval
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<time.h>

#define MAX_SIZE 20
#define PI 3.141592653589

struct point{
    int x;
    int y;
};

void generate_points(struct point points[], int size){
    int i;
    for(i=0;i<size;i++){
        points[i].x = rand()%MAX_SIZE;
        points[i].y = rand()%MAX_SIZE;
    }
}

int distance(struct point a, struct point b){
    int dx = abs(a.x-b.x);
    int dy = abs(a.y-b.y);
    return pow(dx+dy,2);
}

int min_distance(struct point points[], int size){
    int min_dist = distance(points[0],points[1]);
    int i;
    for(i=1;i<size;i++){
        int dist = distance(points[0],points[i]);
        if(dist<min_dist){
            min_dist = dist;
        }
    }
    return min_dist;
}

void print_points(struct point points[], int size){
    int i;
    for(i=0;i<size;i++){
        printf("(%d,%d)\n",points[i].x,points[i].y);
    }
}

int main(){
    int size;
    srand(time(0));
    printf("Enter the number of points: ");
    scanf("%d",&size);
    struct point points[MAX_SIZE];
    generate_points(points,size);
    printf("The points are:\n");
    print_points(points,size);
    int min_dist = min_distance(points,size);
    printf("The minimum distance between two points is %d\n",min_dist);
    return 0;
}