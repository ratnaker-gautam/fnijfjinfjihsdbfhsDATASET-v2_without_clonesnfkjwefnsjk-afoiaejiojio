//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<math.h>

#define MAX 100

struct item{
    char name[50];
    int code;
    float price;
    int quantity;
};

void main(){
    int choice,i,j,n,code;
    char ch;
    float sum=0;
    struct item warehouse[MAX];

    printf("\nWelcome to the Warehouse Management System\n");

    for(i=0;i<MAX;i++){
        warehouse[i].code=-1;
    }

    while(1){
        system("clear");
        printf("\n\n1.Add Item\n2.Display Items\n3.Update Item Details\n4.Delete Item\n5.Exit\n");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                printf("\nEnter the name of the item: ");
                scanf("%s",warehouse[n].name);

                printf("\nEnter the code of the item: ");
                scanf("%d",&warehouse[n].code);

                printf("\nEnter the price of the item: ");
                scanf("%f",&warehouse[n].price);

                printf("\nEnter the quantity of the item: ");
                scanf("%d",&warehouse[n].quantity);

                n++;
                break;

            case 2:
                printf("\nName\tCode\tPrice\tQuantity\n");
                for(i=0;i<n;i++){
                    printf("%s\t%d\t%.2f\t%d\n",warehouse[i].name,warehouse[i].code,warehouse[i].price,warehouse[i].quantity);
                }
                break;

            case 3:
                printf("\nEnter the code of the item to be updated: ");
                scanf("%d",&code);

                for(i=0;i<n;i++){
                    if(warehouse[i].code==code){
                        printf("\nEnter the new name of the item: ");
                        scanf("%s",warehouse[i].name);

                        printf("\nEnter the new price of the item: ");
                        scanf("%f",&warehouse[i].price);

                        printf("\nEnter the new quantity of the item: ");
                        scanf("%d",&warehouse[i].quantity);

                        break;
                    }
                }

                break;

            case 4:
                printf("\nEnter the code of the item to be deleted: ");
                scanf("%d",&code);

                for(i=0;i<n;i++){
                    if(warehouse[i].code==code){
                        warehouse[i].code=-1;
                        break;
                    }
                }

                break;

            case 5:
                exit(0);

            default:
                printf("\nInvalid choice");
        }
    }
}