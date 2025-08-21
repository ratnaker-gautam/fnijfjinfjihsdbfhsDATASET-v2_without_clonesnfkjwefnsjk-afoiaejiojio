//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 100

int percolation_matrix[SIZE][SIZE];
int count = 0;

void init_matrix() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            percolation_matrix[i][j] = 0;
        }
    }
}

void generate_percolation() {
    srand(time(NULL));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(rand() % 2 == 1) {
                percolation_matrix[i][j] = 1;
            }
        }
    }
}

void display_matrix() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(percolation_matrix[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbours(int x, int y) {
    int count = 0;
    if(x > 0 && percolation_matrix[x-1][y] == 1) {
        count++;
    }
    if(x < SIZE-1 && percolation_matrix[x+1][y] == 1) {
        count++;
    }
    if(y > 0 && percolation_matrix[x][y-1] == 1) {
        count++;
    }
    if(y < SIZE-1 && percolation_matrix[x][y+1] == 1) {
        count++;
    }
    return count;
}

void percolation() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(percolation_matrix[i][j] == 1) {
                int neighbours = check_neighbours(i, j);
                if(neighbours == 1) {
                    percolation_matrix[i][j] = 2;
                } else if(neighbours == 2) {
                    percolation_matrix[i][j] = 1;
                } else {
                    percolation_matrix[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    init_matrix();
    generate_percolation();
    display_matrix();
    percolation();
    display_matrix();
    printf("Total %d sites percolated.\n", count);
    return 0;
}