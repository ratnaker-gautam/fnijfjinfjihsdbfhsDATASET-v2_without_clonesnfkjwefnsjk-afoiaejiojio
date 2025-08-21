//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, from, to, aux;
    printf("Enter the number of disks (n): ");
    scanf("%d", &n);
    
    printf("Enter the initial pole (from): ");
    scanf("%d", &from);
    
    printf("Enter the final pole (to): ");
    scanf("%d", &to);
    
    // Create a stack to store the poles
    int stack[n + 1];
    
    // Initialize the stack with the initial pole
    stack[0] = from;
    
    // Create a temporary variable to store the pole
    int temp;
    
    // Helper function to move a disk from one pole to another
    void moveDisk(int from, int to, int n) {
        int aux;
        
        // Move the disk from the source pole to the destination pole
        aux = stack[from];
        stack[from] = stack[to];
        stack[to] = aux;
        
        // Print the current state of the stack
        printf("Move disk %d from pole %d to pole %d\n", n, from, to);
        
        // Print the stack in reverse order to simulate the process of moving the disk
        for (int i = n; i >= 0; i--) {
            printf("%d ", stack[i]);
        }
        printf("\n");
    }
    
    // Move all the disks from the initial pole to the final pole
    for (int i = 1; i <= n; i++) {
        moveDisk(from, to, i);
    }
    
    // Move the last disk from the initial pole to the destination pole
    moveDisk(from, to, n);
    
    return 0;
}