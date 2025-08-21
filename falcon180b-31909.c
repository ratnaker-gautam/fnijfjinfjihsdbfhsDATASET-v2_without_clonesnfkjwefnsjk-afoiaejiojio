//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

struct Item{
    char name[50];
    int quantity;
    float price;
};

struct Warehouse{
    struct Item items[MAX];
    int count;
};

void addItem(struct Warehouse* w,char* name,int qty,float price){
    int i;
    for(i=0;i<w->count;i++){
        if(strcmp(w->items[i].name,name)==0){
            w->items[i].quantity+=qty;
            return;
        }
    }
    strcpy(w->items[w->count].name,name);
    w->items[w->count].quantity=qty;
    w->items[w->count].price=price;
    w->count++;
}

void displayItems(struct Warehouse* w){
    int i;
    for(i=0;i<w->count;i++){
        printf("\nItem Name: %s\nQuantity: %d\nPrice: %.2f\n",w->items[i].name,w->items[i].quantity,w->items[i].price);
    }
}

void searchItem(struct Warehouse* w,char* name){
    int i;
    for(i=0;i<w->count;i++){
        if(strcmp(w->items[i].name,name)==0){
            printf("\nItem Found!\n");
            displayItems(w);
            return;
        }
    }
    printf("\nItem Not Found!");
}

void main(){
    struct Warehouse w;
    w.count=0;
    char ch;
    do{
        printf("\nWelcome to the Medieval Warehouse Management System\n");
        printf("\n1.Add Item\n2.Display Items\n3.Search Item\n4.Exit\n");
        scanf("%d",&ch);
        switch(ch){
            case 1:
                char name[50];
                int qty;
                float price;
                printf("\nEnter Item Name: ");
                scanf("%s",name);
                printf("\nEnter Quantity: ");
                scanf("%d",&qty);
                printf("\nEnter Price: ");
                scanf("%f",&price);
                addItem(&w,name,qty,price);
                break;
            case 2:
                displayItems(&w);
                break;
            case 3:
                char searchName[50];
                printf("\nEnter Item Name to Search: ");
                scanf("%s",searchName);
                searchItem(&w,searchName);
                break;
            case 4:
                printf("\nThank you for using the Medieval Warehouse Management System!");
                break;
            default:
                printf("\nInvalid Choice!");
        }
    }while(ch!=4);
}