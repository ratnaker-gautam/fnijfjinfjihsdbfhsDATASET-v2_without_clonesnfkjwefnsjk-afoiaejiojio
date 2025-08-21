//GEMINI-pro DATASET v1.0 Category: Educational ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Watson's assistant function
int findSuspect(int suspects[][2], int num_suspects, int time, int location) {
    for (int i = 0; i < num_suspects; i++) {
        if (suspects[i][0] <= time && suspects[i][1] >= time && suspects[i][2] == location) {
            return i;
        }
    }
    return -1;
}

// Sherlock's main investigation function
void investigate(int cases[][4], int num_cases, int suspects[][3], int num_suspects) {
    for (int i = 0; i < num_cases; i++) {
        int suspect = findSuspect(suspects, num_suspects, cases[i][1], cases[i][2]);
        if (suspect != -1) {
            printf("Case %d: Suspect %d\n", cases[i][0], suspect + 1);
        } else {
            printf("Case %d: No suspect found\n", cases[i][0]);
        }
    }
}

int main() {
    // Define the cases
    int cases[][4] = {
        {1, 10, 20, 1},
        {2, 20, 30, 2},
        {3, 30, 40, 1},
        {4, 40, 50, 2},
        {5, 50, 60, 1},
    };
    int num_cases = sizeof(cases) / sizeof(cases[0]);

    // Define the suspects
    int suspects[][3] = {
        {10, 20, 1},
        {20, 30, 2},
        {30, 40, 1},
        {40, 50, 2},
        {50, 60, 1},
    };
    int num_suspects = sizeof(suspects) / sizeof(suspects[0]);

    // Conduct the investigation
    investigate(cases, num_cases, suspects, num_suspects);

    return 0;
}