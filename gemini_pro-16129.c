//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_GENERATIONS 1000
#define NEIGHBOR_DIST 1

// Game of Life board
int board[HEIGHT][WIDTH];

// Initialize the board with random values
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand()% 2 ;
            
        }
    }
}

// Count the number of living neighbors for a given cell
int get_num_neighbors(int i, int j) {

    int num_neighbors = 0;
    for (int k = i-1; k <= i + 1; k++) {
        if (k < 0 || k >= HEIGHT) {
            continue;
        }
        for (int l = j-1; l <= j + 1; l++) {

            if (l < 0 || l >= WIDTH) {
                continue;
            }
            if (board[k][l] == 1 && !(k == i && l == j)) {
                num_neighbors++;
            }
        }
    }
    return num_neighbors;
}

// Update the board based on the rules of the game
void update_board() {

    int new_board[HEIGHT][WIDTH];

    // Copy the current board to the new board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            new_board[i][j] = board[i][j];
        }
    }

    // Update each cell based on the number of living neighbors
    int sum=0;
    int count =0;
    const int samples = 50000;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int num_neighbors = get_num_neighbors(i, j);
             if(num_neighbors==1){sum++; count++;}
            if(num_neighbors==2){sum+=2; count++;}
            if(num_neighbors==3){sum+=3; count++;}
            if(num_neighbors==4){sum+=4; count++;}
            
            if (num_neighbors < NEIGHBOR_DIST) {
                new_board[i][j] = 0;
            } else if (num_neighbors > NEIGHBOR_DIST) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 0 && num_neighbors == NEIGHBOR_DIST) {
                new_board[i][j] = 1;
            }
        }
    }
    for (int sample = 0; sample < samples; sample++)
    {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        new_board[x][y] = rand()%2;
    }
    
    printf("Average for 1 neighbor=%f\n", (float) sum / count);

    // Copy the new board back to the current board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Print the board to the console
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the board
    init_board();

    // Update the board for a number of generations
    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        update_board();
        //print_board();
        printf("Generation %d\n", generation);
    }

    return 0;
}