//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: relaxed
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
#include<time.h>

//Function to calculate the distance between two points
double distance(int x1, int y1, int x2, int y2)
{
    return sqrt(pow(x2-x1,2)+pow(y2-y1,2));
}

//Function to generate random points within a square
void generatePoints(int numPoints, int sideLength, int **points)
{
    srand(time(NULL));
    for(int i=0; i<numPoints; i++)
    {
        points[i][0] = rand()%sideLength + 1;
        points[i][1] = rand()%sideLength + 1;
    }
}

//Function to sort the points based on their distance from a given point
void sortPoints(int numPoints, int **points, int x, int y)
{
    for(int i=0; i<numPoints-1; i++)
    {
        for(int j=i+1; j<numPoints; j++)
        {
            if(distance(points[i][0], points[i][1], x, y) > distance(points[j][0], points[j][1], x, y))
            {
                int tempX = points[i][0];
                int tempY = points[i][1];
                points[i][0] = points[j][0];
                points[i][1] = points[j][1];
                points[j][0] = tempX;
                points[j][1] = tempY;
            }
        }
    }
}

//Function to print the points
void printPoints(int numPoints, int **points)
{
    for(int i=0; i<numPoints; i++)
    {
        printf("(%d,%d)\n", points[i][0], points[i][1]);
    }
}

int main()
{
    int numPoints;
    printf("Enter the number of points: ");
    scanf("%d", &numPoints);

    int sideLength = 100;
    int **points = (int **)malloc(numPoints*sizeof(int *));
    for(int i=0; i<numPoints; i++)
    {
        points[i] = (int *)malloc(2*sizeof(int));
    }

    generatePoints(numPoints, sideLength, points);
    printf("Random points:\n");
    printPoints(numPoints, points);

    int x, y;
    printf("Enter the coordinates of the reference point: ");
    scanf("%d %d", &x, &y);

    sortPoints(numPoints, points, x, y);
    printf("\nSorted points based on distance from (%d,%d):\n", x, y);
    printPoints(numPoints, points);

    free(points);
    return 0;
}