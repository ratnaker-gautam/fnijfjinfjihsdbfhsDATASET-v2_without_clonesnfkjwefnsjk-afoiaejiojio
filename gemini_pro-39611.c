//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define PLAYERS 3
#define CARDS 40
#define MAX_HAND 5
#define MIN_BET 100
int table[9][9], moves[4] = {1, 0, -1, 0}, *cards;

int deal(int *p) {
    int v, i;
    while (!*p) {
        v = rand() % CARDS;
        for (i = 0; i < *p; i++) if (cards[i] == v) break;
        if (i == *p) { cards[*p] = v; *p += 1; }
    }
    return v;
}

int bet(int p1, int p2, int p3) {
    int b1, b2, b3;
    while (1) {
        printf("Player %d, what's your bet? [Min. %d]\n", p1 + 1, MIN_BET);
        scanf("%d", &b1);
        if (b1 >= MIN_BET) break;
        printf("Invalid bet. Please try again.\n");
    }
    while (1) {
        printf("Player %d, what's your bet? [Min. %d]\n", p2 + 1, MIN_BET);
        scanf("%d", &b2);
        if (b2 >= MIN_BET) break;
        printf("Invalid bet. Please try again.\n");
    }
    while (1) {
        printf("Player %d, what's your bet? [Min. %d]\n", p3 + 1, MIN_BET);
        scanf("%d", &b3);
        if (b3 >= MIN_BET) break;
        printf("Invalid bet. Please try again.\n");
    }
    return b1 + b2 + b3;
}

int play(int p1, int p2, int p3, int m) {
    int p[3] = {p1, p2, p3}, c[3] = {0, 0, 0}, m2[4], m3[4], m4[4];
    while (m--) {
        int i, j, k;
        for (i = 0; i < 3; i++) {
            printf("Player %d, what's your move? (W/A/S/D)\n", p[i] + 1);
            char s;
            scanf("\n%c", &s);
            switch (s) {
            case 'W': m2[i] = m3[i] = m4[i] = moves[0]; break;
            case 'A': m2[i] = m3[i] = m4[i] = moves[1]; break;
            case 'S': m2[i] = m3[i] = m4[i] = moves[2]; break;
            case 'D': m2[i] = m3[i] = m4[i] = moves[3]; break;
            }
            for (j = 1;; j++) {
                switch (s) {
                case 'W': m2[i] = m3[i] = m4[i] = moves[0] * j; break;
                case 'A': m2[i] = m3[i] = m4[i] = moves[1] * j; break;
                case 'S': m2[i] = m3[i] = m4[i] = moves[2] * j; break;
                case 'D': m2[i] = m3[i] = m4[i] = moves[3] * j; break;
                }
                if (table[p[i] / 3 + m2[i]][p[i] % 3 + m3[i]] || table[p[i] / 3 + m4[i]][p[i] % 3 + m4[i]]) break;
            }
            for (j = 0, k = 1;; j++, k--) {
                while (table[p[i] / 3 + moves[0] * k][p[i] % 3 + moves[1] * k]) k--;
                while (table[p[i] / 3 + moves[0] * k][p[i] % 3 + moves[1] * k] == -1) k--;
                if (k == 0) {
                    table[p[i] / 3 + moves[0] * k][p[i] % 3 + moves[1] * k] = c[i];
                    c[i]++;
                    if (c[i] == MAX_HAND) break;
                    p[i] += (9 * moves[0] + moves[1]);
                }
            }
        }
    }
    return 0;
}

int main() {
    cards = (int*)malloc(sizeof(int) * CARDS);
    int i, j;
    while (1) {
        for (i = 0; i < 9; i++) for (j = 0; j < 9; j++) table[i][j] = 0;
        int s = deal(cards);
        table[s / 9][s % 9] = -1;
        play(deal(cards), deal(cards), deal(cards), 10);
        for (i = 0; i < 9; i++) {
            for (j = 0; j < 9; j++) printf("%2d ", table[i][j]);
            printf("\n");
        }
    }
    return 0;
}