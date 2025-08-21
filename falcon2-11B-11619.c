//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: irregular
#include <stdio.h>

int main() {
    int num_disks, i, source_rod, target_rod;
    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);
    printf("Enter the rod from which disks should be moved: ");
    scanf("%d", &source_rod);
    printf("Enter the rod to which disks should be moved: ");
    scanf("%d", &target_rod);
    
    int source[num_disks], target[num_disks];
    printf("Enter the order of disks on the source rod: ");
    for (i = 0; i < num_disks; i++) {
        scanf("%d", &source[i]);
    }
    printf("Enter the order of disks on the target rod: ");
    for (i = 0; i < num_disks; i++) {
        scanf("%d", &target[i]);
    }
    
    printf("Source rod: ");
    for (i = 0; i < num_disks; i++) {
        printf("%d ", source[i]);
    }
    printf("\nTarget rod: ");
    for (i = 0; i < num_disks; i++) {
        printf("%d ", target[i]);
    }
    
    printf("\n");
    
    int move_disk(int source, int target, int num_disks) {
        if (num_disks == 1) {
            printf("Move disk %d from rod %d to rod %d.\n", source, source, target);
            return 0;
        } else {
            printf("Move disk %d from rod %d to rod %d.\n", source, source, target);
            return move_disk(source-1, target, num_disks-1);
        }
    }
    
    move_disk(num_disks-1, 0, num_disks);
    
    printf("Target rod: ");
    for (i = 0; i < num_disks; i++) {
        printf("%d ", target[i]);
    }
    printf("\n");
    
    return 0;
}