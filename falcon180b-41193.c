//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NUM (100)

int main() {
    int nums[MAX_NUM];
    int num_count = 0;
    int choice;

    //initialize nums array
    for(int i=0;i<MAX_NUM;i++) {
        nums[i] = 0;
    }

    //menu
    while(true) {
        system("clear");
        printf("MENU\n");
        printf("1. Add number\n");
        printf("2. Remove number\n");
        printf("3. Display numbers\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch(choice) {
            case 1:
                if(num_count >= MAX_NUM) {
                    printf("Array is full!\n");
                    break;
                }
                printf("Enter the number to add: ");
                scanf("%d",&nums[num_count]);
                num_count++;
                break;

            case 2:
                if(num_count <= 0) {
                    printf("Array is empty!\n");
                    break;
                }
                printf("Enter the number to remove: ");
                scanf("%d",&nums[--num_count]);
                break;

            case 3:
                if(num_count <= 0) {
                    printf("Array is empty!\n");
                    break;
                }
                printf("Numbers in the array:\n");
                for(int i=0;i<num_count;i++) {
                    printf("%d ",nums[i]);
                }
                printf("\n");
                break;

            case 4:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}