//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

typedef struct {
    int room_no;
    char type[20];
    int price;
    int status;
}room;

void main() {
    int choice,i;
    char ch;
    FILE *fp;
    room hotel[MAX];

    fp=fopen("hotel.dat","rb");
    if(fp==NULL) {
        printf("File not found\n");
        exit(0);
    }

    for(i=0;i<MAX;i++) {
        fread(&hotel[i],sizeof(room),1,fp);
    }
    fclose(fp);

    do {
        printf("\n\nHOTEL MANAGEMENT SYSTEM\n");
        printf("1.Book a Room\n");
        printf("2.Check Status\n");
        printf("3.Cancel Booking\n");
        printf("4.Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch(choice) {
            case 1:
                printf("Enter room type: ");
                scanf("%s",hotel[0].type);
                printf("Enter number of days: ");
                scanf("%d",&hotel[0].price);
                hotel[0].status=1;
                break;

            case 2:
                printf("Enter room number: ");
                scanf("%d",&i);
                printf("Room %d is ",i);

                if(hotel[i].status==1) {
                    printf("Booked\n");
                }
                else {
                    printf("Available\n");
                }
                break;

            case 3:
                printf("Enter room number: ");
                scanf("%d",&i);

                if(hotel[i].status==1) {
                    hotel[i].status=0;
                    printf("Booking Cancelled\n");
                }
                else {
                    printf("No booking found\n");
                }
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice\n");
        }

    }while(1);
}