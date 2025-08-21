//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define B 8 
#define W 1 
#define BCK ' '
#define WHT 'X' 
#define BLK 'O' 

char brd[B][B]; 

void prt() { 
	for (int r = 0; r < B; r++) { 
		for (int c = 0; c < B; c++) 
			printf("%c ", brd[r][c]); 
		printf("\n"); 
	} 
	printf("\n"); 
} 

void init() { 
	for (int r = 0; r < B; r++) { 
		for (int c = 0; c < B; c++) { 
			if ((r + c) % 2 == 1) { 
				if (r < 3) brd[r][c] = WHT; 
				else if (r > 4) brd[r][c] = BLK; 
				else brd[r][c] = BCK; 
			} 
			else 
				brd[r][c] = BCK; 
		} 
	} 
} 

int mv(int sr, int sc, int tr, int tc) { 
	if (brd[tr][tc] == BCK && (tr - sr == 1 || tr - sr == -1) && 
		(sc - tc == 1 || sc - tc == -1) ) { 
		brd[tr][tc] = brd[sr][sc]; 
		brd[sr][sc] = BCK; 
		return 1; 
	} 
	return 0; 
} 

int capture(int sr, int sc, int tr, int tc) { 
	if (brd[tr][tc] == BCK && (tr - sr == 2 || tr - sr == -2) && 
		(sc - tc == 2 || sc - tc == -2) ) { 
		int mid_r = (sr + tr) / 2; 
		int mid_c = (sc + tc) / 2; 
		if (brd[mid_r][mid_c] != BCK) { 
			brd[tr][tc] = brd[sr][sc]; 
			brd[mid_r][mid_c] = BCK; 
			brd[sr][sc] = BCK; 
			return 1; 
		} 
	} 
	return 0; 
} 

int main() { 
	int sr, sc, tr, tc; 
	init(); 
	prt(); 
	while (1) { 
		printf("Move from (row col) to (row col) : "); 
		scanf("%d %d %d %d", &sr, &sc, &tr, &tc); 
		if (mv(sr, sc, tr, tc)) 
			prt(); 
		else if (capture(sr, sc, tr, tc)) 
			prt(); 
		else 
			printf("Invalid move, try again.\n"); 
	} 
	return 0; 
}