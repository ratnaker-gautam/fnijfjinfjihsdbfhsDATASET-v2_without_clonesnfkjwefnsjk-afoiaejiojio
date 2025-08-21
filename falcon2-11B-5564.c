//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Array to hold the cards
int cards[10][10] = {
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
    {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
    {2, 3, 4, 5, 6, 7, 8, 9, 0, 1},
    {8, 9, 0, 1, 2, 3, 4, 5, 6, 7},
    {4, 5, 6, 7, 8, 9, 0, 1, 2, 3},
    {6, 7, 8, 9, 0, 1, 2, 3, 4, 5},
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
    {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
    {2, 3, 4, 5, 6, 7, 8, 9, 0, 1},
    {8, 9, 0, 1, 2, 3, 4, 5, 6, 7}
};

void display_cards() {
    int i, j;
    printf("Card 1: %d\n", cards[0][0]);
    printf("Card 2: %d\n", cards[0][1]);
    printf("Card 3: %d\n", cards[0][2]);
    printf("Card 4: %d\n", cards[0][3]);
    printf("Card 5: %d\n", cards[0][4]);
    printf("Card 6: %d\n", cards[0][5]);
    printf("Card 7: %d\n", cards[0][6]);
    printf("Card 8: %d\n", cards[0][7]);
    printf("Card 9: %d\n", cards[0][8]);
    printf("Card 10: %d\n", cards[0][9]);

    printf("Card 11: %d\n", cards[1][0]);
    printf("Card 12: %d\n", cards[1][1]);
    printf("Card 13: %d\n", cards[1][2]);
    printf("Card 14: %d\n", cards[1][3]);
    printf("Card 15: %d\n", cards[1][4]);
    printf("Card 16: %d\n", cards[1][5]);
    printf("Card 17: %d\n", cards[1][6]);
    printf("Card 18: %d\n", cards[1][7]);
    printf("Card 19: %d\n", cards[1][8]);
    printf("Card 20: %d\n", cards[1][9]);

    printf("Card 21: %d\n", cards[2][0]);
    printf("Card 22: %d\n", cards[2][1]);
    printf("Card 23: %d\n", cards[2][2]);
    printf("Card 24: %d\n", cards[2][3]);
    printf("Card 25: %d\n", cards[2][4]);
    printf("Card 26: %d\n", cards[2][5]);
    printf("Card 27: %d\n", cards[2][6]);
    printf("Card 28: %d\n", cards[2][7]);
    printf("Card 29: %d\n", cards[2][8]);
    printf("Card 30: %d\n", cards[2][9]);

    printf("Card 31: %d\n", cards[3][0]);
    printf("Card 32: %d\n", cards[3][1]);
    printf("Card 33: %d\n", cards[3][2]);
    printf("Card 34: %d\n", cards[3][3]);
    printf("Card 35: %d\n", cards[3][4]);
    printf("Card 36: %d\n", cards[3][5]);
    printf("Card 37: %d\n", cards[3][6]);
    printf("Card 38: %d\n", cards[3][7]);
    printf("Card 39: %d\n", cards[3][8]);
    printf("Card 40: %d\n", cards[3][9]);

    printf("Card 41: %d\n", cards[4][0]);
    printf("Card 42: %d\n", cards[4][1]);
    printf("Card 43: %d\n", cards[4][2]);
    printf("Card 44: %d\n", cards[4][3]);
    printf("Card 45: %d\n", cards[4][4]);
    printf("Card 46: %d\n", cards[4][5]);
    printf("Card 47: %d\n", cards[4][6]);
    printf("Card 48: %d\n", cards[4][7]);
    printf("Card 49: %d\n", cards[4][8]);
    printf("Card 50: %d\n", cards[4][9]);

    printf("Card 51: %d\n", cards[5][0]);
    printf("Card 52: %d\n", cards[5][1]);
    printf("Card 53: %d\n", cards[5][2]);
    printf("Card 54: %d\n", cards[5][3]);
    printf("Card 55: %d\n", cards[5][4]);
    printf("Card 56: %d\n", cards[5][5]);
    printf("Card 57: %d\n", cards[5][6]);
    printf("Card 58: %d\n", cards[5][7]);
    printf("Card 59: %d\n", cards[5][8]);
    printf("Card 60: %d\n", cards[5][9]);

    printf("Card 61: %d\n", cards[6][0]);
    printf("Card 62: %d\n", cards[6][1]);
    printf("Card 63: %d\n", cards[6][2]);
    printf("Card 64: %d\n", cards[6][3]);
    printf("Card 65: %d\n", cards[6][4]);
    printf("Card 66: %d\n", cards[6][5]);
    printf("Card 67: %d\n", cards[6][6]);
    printf("Card 68: %d\n", cards[6][7]);
    printf("Card 69: %d\n", cards[6][8]);
    printf("Card 70: %d\n", cards[6][9]);

    printf("Card 71: %d\n", cards[7][0]);
    printf("Card 72: %d\n", cards[7][1]);
    printf("Card 73: %d\n", cards[7][2]);
    printf("Card 74: %d\n", cards[7][3]);
    printf("Card 75: %d\n", cards[7][4]);
    printf("Card 76: %d\n", cards[7][5]);
    printf("Card 77: %d\n", cards[7][6]);
    printf("Card 78: %d\n", cards[7][7]);
    printf("Card 79: %d\n", cards[7][8]);
    printf("Card 80: %d\n", cards[7][9]);

    printf("Card 81: %d\n", cards[8][0]);
    printf("Card 82: %d\n", cards[8][1]);
    printf("Card 83: %d\n", cards[8][2]);
    printf("Card 84: %d\n", cards[8][3]);
    printf("Card 85: %d\n", cards[8][4]);
    printf("Card 86: %d\n", cards[8][5]);
    printf("Card 87: %d\n", cards[8][6]);
    printf("Card 88: %d\n", cards[8][7]);
    printf("Card 89: %d\n", cards[8][8]);
    printf("Card 90: %d\n", cards[8][9]);

    printf("Card 91: %d\n", cards[9][0]);
    printf("Card 92: %d\n", cards[9][1]);
    printf("Card 93: %d\n", cards[9][2]);
    printf("Card 94: %d\n", cards[9][3]);
    printf("Card 95: %d\n", cards[9][4]);
    printf("Card 96: %d\n", cards[9][5]);
    printf("Card 97: %d\n", cards[9][6]);
    printf("Card 98: %d\n", cards[9][7]);
    printf("Card 99: %d\n", cards[9][8]);
    printf("Card 100: %d\n", cards[9][9]);
}

int main() {
    display_cards();
    return 0;
}