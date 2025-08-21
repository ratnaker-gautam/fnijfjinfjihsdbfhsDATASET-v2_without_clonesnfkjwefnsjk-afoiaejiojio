//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: high level of detail
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_TRIES 100
#define MAX_DISTANCE 100000

//Function to calculate the distance between two points
float distance(int x1, int y1, int x2, int y2)
{
    return sqrt(pow((x2-x1),2) + pow((y2-y1),2));
}

//Function to generate a random number between 0 and 1
float rand_num()
{
    return (float)rand()/RAND_MAX;
}

//Function to check if a point is inside the circle
int is_inside(int x, int y, int xc, int yc, int r)
{
    float dist = distance(x, y, xc, yc);
    if(dist <= r)
        return 1;
    else
        return 0;
}

//Function to simulate an alien invasion
void alien_invasion(int xc, int yc, int r, int num_aliens, int max_tries)
{
    int i, j, x, y, inside = 0;
    srand(time(0));

    for(i=0; i<num_aliens; i++)
    {
        x = rand()%(2*r) - r;
        y = rand()%(2*r) - r;

        while(!is_inside(x, y, xc, yc, r))
        {
            x = rand()%(2*r) - r;
            y = rand()%(2*r) - r;
        }

        printf("Alien %d landed at (%d,%d)\n", i+1, x, y);
        inside++;
    }

    if(inside == 0)
        printf("No aliens landed inside the circle.\n");
    else if(inside == num_aliens)
        printf("All aliens landed inside the circle.\n");
    else
        printf("Only %d out of %d aliens landed inside the circle.\n", inside, num_aliens);
}

int main()
{
    int xc, yc, r, num_aliens, max_tries;

    //Get user input
    printf("Enter the coordinates of the center of the circle: ");
    scanf("%d %d", &xc, &yc);

    printf("Enter the radius of the circle: ");
    scanf("%d", &r);

    printf("Enter the number of aliens: ");
    scanf("%d", &num_aliens);

    printf("Enter the maximum number of tries for each alien: ");
    scanf("%d", &max_tries);

    //Simulate alien invasion
    alien_invasion(xc, yc, r, num_aliens, max_tries);

    return 0;
}