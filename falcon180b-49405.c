//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: all-encompassing
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define max 100

int main()
{
    int i,j,k;
    float a,b,c,d,e,f,g,h;

    printf("Enter the coordinates of the three vertices of the triangle:\n");
    scanf("%f %f %f",&a,&b,&c);
    scanf("%f %f %f",&d,&e,&f);
    scanf("%f %f %f",&g,&h,&j);

    //calculating the area of the triangle
    float s=(a+b+c)/2;
    float area=sqrt(s*(s-a)*(s-b)*(s-c));

    //calculating the perimeter of the triangle
    float perimeter=a+b+c;

    //calculating the centroid of the triangle
    float x= (a+b+c)/3;
    float y= (a+b+c)/3;

    //calculating the inradius of the triangle
    float inradius=area/(s*(s-a)*(s-b)*(s-c));

    //calculating the circumradius of the triangle
    float circumradius=2*area/perimeter;

    //calculating the orthocenter of the triangle
    float mx= (b+c)/2;
    float my= (a+c)/2;
    float m= (a+b)/2;
    float n= mx-m;
    float o= my-m;
    float x1= m+n/3;
    float y1= m+o/3;
    float x2= m+2*n/3;
    float y2= m+2*o/3;

    //printing the results
    printf("\nArea of the triangle = %.2f\n",area);
    printf("Perimeter of the triangle = %.2f\n",perimeter);
    printf("Centroid of the triangle = (%.2f, %.2f)\n",x,y);
    printf("Inradius of the triangle = %.2f\n",inradius);
    printf("Circumradius of the triangle = %.2f\n",circumradius);
    printf("Orthocenter of the triangle = (%.2f, %.2f)\n",x1,y1);
    printf("Orthocenter of the triangle = (%.2f, %.2f)\n",x2,y2);

    return 0;
}