//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Grid size
#define M 100 // Number of iterations
#define P 0.5 // Probability of a site being open

// Function to check if a site is open or not
int check(int x, int y)
{
    if (x < 0 || x >= N || y < 0 || y >= N)
        return 0;
    else
        return 1;
}

// Function to calculate the number of open neighbors of a site
int count_neighbors(int x, int y)
{
    int count = 0;
    if (check(x - 1, y))
        count++;
    if (check(x + 1, y))
        count++;
    if (check(x, y - 1))
        count++;
    if (check(x, y + 1))
        count++;
    if (check(x - 1, y - 1))
        count++;
    if (check(x + 1, y + 1))
        count++;
    if (check(x - 1, y + 1))
        count++;
    if (check(x + 1, y - 1))
        count++;
    return count;
}

// Function to simulate percolation
void percolate()
{
    int x, y;
    srand(time(0));
    for (int i = 0; i < M; i++)
    {
        x = rand() % N;
        y = rand() % N;
        if (check(x, y))
        {
            if (count_neighbors(x, y) == 0)
            {
                printf("Closing site (%d,%d)\n", x, y);
            }
        }
        else
        {
            if (count_neighbors(x, y) == 3)
            {
                printf("Opening site (%d,%d)\n", x, y);
            }
        }
    }
}

int main()
{
    percolate();
    return 0;
}