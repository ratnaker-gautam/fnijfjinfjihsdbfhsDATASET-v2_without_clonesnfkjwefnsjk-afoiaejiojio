//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: invasive
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

struct item{
    char name[20];
    float price;
};

struct bill{
    int num_items;
    struct item items[MAX];
    float total;
};

void display_menu(struct item menu[], int num_items){
    printf("Menu:\n");
    for(int i=0;i<num_items;i++){
        printf("%d. %s - $%.2f\n",i+1,menu[i].name,menu[i].price);
    }
}

void add_item(struct bill* bill, struct item menu[], int num_items){
    int choice;
    printf("Enter the number of the item you want to order:\n");
    scanf("%d",&choice);
    choice--;
    if(choice>=0 && choice<num_items){
        strcpy(bill->items[bill->num_items].name,menu[choice].name);
        bill->items[bill->num_items].price = menu[choice].price;
        bill->num_items++;
        printf("Item added to the bill.\n");
    }
    else{
        printf("Invalid choice.\n");
    }
}

void calculate_total(struct bill* bill){
    bill->total = 0;
    for(int i=0;i<bill->num_items;i++){
        bill->total += bill->items[i].price;
    }
}

void print_bill(struct bill* bill){
    printf("Bill:\n");
    printf("--------------------\n");
    for(int i=0;i<bill->num_items;i++){
        printf("%s - $%.2f\n",bill->items[i].name,bill->items[i].price);
    }
    printf("Total: $%.2f\n",bill->total);
    printf("--------------------\n");
}

int main(){
    struct item menu[] = {{"Coffee",2.50},{"Tea",1.50},{"Coke",1.75},{"Pepsi",1.75},{"Water",1.00}};
    int num_items = sizeof(menu)/sizeof(menu[0]);

    struct bill bill;
    bill.num_items = 0;

    int choice;
    while(1){
        display_menu(menu,num_items);
        printf("1. Order\n2. View Bill\n3. Exit\n");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                add_item(&bill,menu,num_items);
                break;
            case 2:
                if(bill.num_items>0){
                    calculate_total(&bill);
                    print_bill(&bill);
                }
                else{
                    printf("No items in the bill.\n");
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}