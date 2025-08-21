//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: expert-level
#include<stdio.h>
#include<stdlib.h>

#define MAX 100

typedef struct {
    int roomNo;
    char type[20];
    int rent;
    int status;
} Room;

int main() {
    Room hotel[MAX];
    int choice, i, j;

    for(i=0; i<MAX; i++) {
        hotel[i].roomNo = i+1;
        hotel[i].status = 0;
        strcpy(hotel[i].type, "Not Allocated");
    }

    while(1) {
        printf("\n\n\t\t\tHotel Management System\n");
        printf("\n1. Room Allocation\n2. Room Status\n3. Check Out\n4. Exit");
        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("\nEnter room number: ");
                scanf("%d", &i);

                if(hotel[i-1].status == 0) {
                    printf("\nEnter guest name: ");
                    scanf("%s", hotel[i-1].type);
                    hotel[i-1].status = 1;
                    printf("\nRoom Allocated Successfully!\n");
                }
                else
                    printf("\nRoom already allocated!\n");
                break;

            case 2:
                for(i=0; i<MAX; i++) {
                    if(hotel[i].status == 1) {
                        printf("\nRoom No. %d is occupied by %s\n", hotel[i].roomNo, hotel[i].type);
                    }
                    else {
                        printf("\nRoom No. %d is vacant\n", hotel[i].roomNo);
                    }
                }
                break;

            case 3:
                printf("\nEnter room number: ");
                scanf("%d", &i);

                if(hotel[i-1].status == 1) {
                    hotel[i-1].status = 0;
                    strcpy(hotel[i-1].type, "Not Allocated");
                    printf("\nRoom Checked Out Successfully!\n");
                }
                else
                    printf("\nRoom is already vacant!\n");
                break;

            case 4:
                exit(0);

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}