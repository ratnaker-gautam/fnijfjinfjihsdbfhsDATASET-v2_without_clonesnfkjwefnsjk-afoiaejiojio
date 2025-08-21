//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: surprised
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define MAX 10

struct stock
{
    char name[20];
    float price;
    int quantity;
};

void main()
{
    int choice,i;
    char ch;
    FILE *fp;
    struct stock s[MAX];

    fp=fopen("stock.txt","rb");

    if(fp==NULL)
    {
        printf("File not found\n");
        exit(0);
    }

    fseek(fp,0,SEEK_SET);

    for(i=0;i<MAX;i++)
    {
        fread(&s[i],sizeof(struct stock),1,fp);
    }

    fclose(fp);

    system("cls");

    do
    {
        printf("\n\n\t\t\tSTOCK MARKET TRACKER\n\n");
        printf("======================================================\n");
        printf("1. Buy Stock\n");
        printf("2. Sell Stock\n");
        printf("3. View Portfolio\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("\nEnter the name of the stock: ");
                scanf("%s",s[0].name);
                printf("Enter the quantity: ");
                scanf("%d",&s[0].quantity);
                printf("Enter the price per share: ");
                scanf("%f",&s[0].price);
                break;

            case 2:
                printf("\nEnter the name of the stock: ");
                scanf("%s",ch);
                for(i=0;i<MAX;i++)
                {
                    if(strcmp(ch,s[i].name)==0)
                    {
                        printf("\nEnter the quantity: ");
                        scanf("%d",&s[i].quantity);
                        break;
                    }
                }
                break;

            case 3:
                system("cls");
                printf("\n\n\t\t\tSTOCK MARKET TRACKER\n\n");
                printf("======================================================\n");
                printf("Name\t\tQuantity\tPrice\n");
                for(i=0;i<MAX;i++)
                {
                    printf("%s\t\t%d\t\t%.2f\n",s[i].name,s[i].quantity,s[i].price);
                }
                break;

            case 4:
                exit(0);

            default:
                printf("\nInvalid choice\n");
        }

    }while(choice!=4);
}