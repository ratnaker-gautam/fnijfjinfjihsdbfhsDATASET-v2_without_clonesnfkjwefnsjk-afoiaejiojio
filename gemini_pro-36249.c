//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Ken Thompson
#include <stdio.h>

#define DIM 9
#define ROWS DIM
#define COLS DIM
#define BOXES (ROWS/3)*(COLS/3)

int vals[ROWS][COLS];
int boxidx[ROWS][COLS];
int rowmask[ROWS][1<<DIM];
int colmask[COLS][1<<DIM];
int boxmask[BOXES][1<<DIM];

int univ = (1<<DIM)-1;

int find_next(int *r, int *c)
{
	for(int i=0; i<DIM; i++)
		for(int j=0; j<DIM; j++)
			if(vals[i][j] == 0) {
				*r = i;
				*c = j;
				return 1;
			}
	return 0;
}

int is_valid(int v, int r, int c)
{
	int b = boxidx[r][c];
	return !(rowmask[r][v] | colmask[c][v] | boxmask[b][v]);
}

int solve(void)
{
	int nr, nc;
	if(!find_next(&nr, &nc))
		return 1;
	for(int i=1; i<=DIM; i++) {
		int v = 1<<i;
		if(is_valid(v, nr, nc)) {
			vals[nr][nc] = i;
			rowmask[nr][v] = colmask[nc][v] = boxmask[boxidx[nr][nc]][v] = univ;
			if(solve())
				return 1;
			vals[nr][nc] = 0;
			rowmask[nr][v] = colmask[nc][v] = boxmask[boxidx[nr][nc]][v] = 0;
		}
	}
	return 0;
}

int main(void)
{
	for(int i=0; i<DIM; i++) {
		for(int j=0; j<DIM; j++)
			boxidx[i][j] = (i/3)*3 + j/3;
	}
	for(int i=0; i<DIM; i++) {
		for(int j=1; j<=DIM; j++) {
			rowmask[i][1<<j] = colmask[i][1<<j] = boxmask[i][1<<j] = univ;
		}
	}
	vals[0][4] = vals[0][5] = 2;
	vals[1][3] = vals[2][2] = vals[2][4] = 5;
	vals[3][4] = vals[4][3] = 1;
	vals[4][7] = vals[5][4] = vals[5][8] = 3;
	vals[6][3] = vals[6][6] = 7;
	vals[7][3] = vals[7][5] = vals[7][8] = 2;
	vals[8][4] = vals[8][5] = 4;
	if(solve()) {
		for(int i=0; i<DIM; i++) {
			for(int j=0; j<DIM; j++)
				printf("%d ", vals[i][j]);
			printf("\n");
		}
	} else
		printf("No solution\n");
	return 0;
}