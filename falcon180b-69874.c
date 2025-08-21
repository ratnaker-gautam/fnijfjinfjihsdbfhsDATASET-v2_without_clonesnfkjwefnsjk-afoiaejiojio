//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

struct room
{
    int room_no;
    char type[10];
    int price;
    int status;
};

void main()
{
    int choice,i;
    char ch;

    struct room r[MAX];

    for(i=0;i<MAX;i++)
    {
        r[i].room_no=i+1;
        r[i].status=0;
    }

    while(1)
    {
        printf("\n\n******** WELCOME TO HOTEL MANAGEMENT SYSTEM ********\n");
        printf("\n1.BOOK A ROOM\n2.CANCEL A ROOM\n3.DISPLAY BOOKINGS\n4.EXIT");
        printf("\nENTER YOUR CHOICE:");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("\nENTER ROOM TYPE(DELUXE/SUITE):");
                scanf("%s",&r[0].type);
                printf("\nENTER NUMBER OF DAYS:");
                scanf("%d",&r[0].price);
                if(r[0].price>0)
                {
                    r[0].status=1;
                    printf("\nBOOKING CONFIRMED\n");
                }
                else
                {
                    printf("\nINVALID PRICE");
                }
                break;

            case 2:
                printf("\nENTER ROOM NUMBER TO CANCEL:");
                scanf("%d",&i);
                if(r[i-1].status==1)
                {
                    r[i-1].status=0;
                    printf("\nCANCELLATION SUCCESSFUL");
                }
                else
                {
                    printf("\nROOM NOT BOOKED");
                }
                break;

            case 3:
                printf("\nBOOKING DETAILS:\n");
                for(i=0;i<MAX;i++)
                {
                    if(r[i].status==1)
                    {
                        printf("\nROOM NUMBER:%d\nROOM TYPE:%s\nNUMBER OF DAYS:%d",r[i].room_no,r[i].type,r[i].price);
                    }
                }
                break;

            case 4:
                printf("\nTHANK YOU FOR USING HOTEL MANAGEMENT SYSTEM");
                exit(0);

            default:
                printf("\nINVALID CHOICE");
        }

        printf("\n\nDO YOU WANT TO CONTINUE?(Y/N):");
        scanf(" %c",&ch);
        if(ch=='n'||ch=='N')
        {
            exit(0);
        }
    }
}