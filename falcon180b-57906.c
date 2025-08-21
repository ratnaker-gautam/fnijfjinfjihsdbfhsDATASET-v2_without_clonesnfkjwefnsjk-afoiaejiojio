//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: real-life
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME 100
#define MAX_PRICE 10

struct item{
    char name[MAX_NAME];
    float price;
};

struct order{
    int num_items;
    struct item items[MAX_ITEMS];
};

void display_menu(struct item items[], int num_items){
    printf("Menu:\n");
    for(int i=0;i<num_items;i++){
        printf("%d. %s - $%.2f\n",i+1,items[i].name,items[i].price);
    }
}

void add_to_order(struct order *order, struct item items[], int num_items){
    int choice;
    scanf("%d",&choice);
    if(choice>=1 && choice<=num_items){
        strcpy(order->items[order->num_items].name,items[choice-1].name);
        order->items[order->num_items].price = items[choice-1].price;
        order->num_items++;
    }
    else{
        printf("Invalid choice\n");
    }
}

void display_order(struct order order){
    printf("Order:\n");
    for(int i=0;i<order.num_items;i++){
        printf("%s - $%.2f\n",order.items[i].name,order.items[i].price);
    }
    printf("Total: $%.2f\n",order.num_items*order.items[0].price);
}

int main(){
    struct item menu[] = {{"Coffee", 2.99},{"Tea", 1.99},{"Coke", 1.49},{"Pepsi", 1.49},{"Sprite", 1.49}};
    int num_menu_items = sizeof(menu)/sizeof(menu[0]);

    struct order order;
    order.num_items = 0;

    while(1){
        display_menu(menu,num_menu_items);
        int choice;
        scanf("%d",&choice);

        switch(choice){
            case 1:
                add_to_order(&order,menu,num_menu_items);
                break;
            case 2:
                display_order(order);
                break;
            case 3:
                printf("Thank you for your order\n");
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}