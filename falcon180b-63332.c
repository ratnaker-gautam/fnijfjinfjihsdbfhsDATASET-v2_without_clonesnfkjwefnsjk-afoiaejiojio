//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: protected
#include<stdio.h>
#include<math.h>
#include<stdlib.h>

#define PI 3.14159265358979323846

typedef struct{
    double x,y;
} Point;

typedef struct{
    double a,b,c;
} Equation;

int main(){
    int choice,n;
    double x1,y1,x2,y2,a,b,c,k,h,w,area,perimeter;
    Point p1,p2;
    Equation eqn;

    printf("Enter the number of sides of the polygon: ");
    scanf("%d",&n);

    p1.x=0;
    p1.y=0;
    p2.x=1;
    p2.y=0;

    for(int i=2;i<=n;i++){
        p2.x=p1.x+sqrt(pow(p2.x-p1.x,2)+pow(p2.y-p1.y,2));
        p2.y=p1.y+sqrt(pow(p2.x-p1.x,2)+pow(p2.y-p1.y,2));
        p1=p2;
    }

    printf("Enter the coordinates of the two points:\n");
    scanf("%lf %lf",&x1,&y1);
    scanf("%lf %lf",&x2,&y2);

    a=y2-y1;
    b=x1-x2;
    c=x2*y1-x1*y2;
    k=(x2*y1-3*x1*y2)/(3*a);
    h=2*k-x2;
    w=3*k-y2;
    area=sqrt(3)*0.5*abs(x1*y2+x2*y1-x1*y1);
    perimeter=sqrt(pow(x2-x1,2)+pow(y2-y1,2))+sqrt(pow(x2-h,2)+pow(y2-k,2))+sqrt(pow(x2-w,2)+pow(y2-k,2));

    printf("The area of the triangle is: %lf\n",area);
    printf("The perimeter of the triangle is: %lf\n",perimeter);

    return 0;
}