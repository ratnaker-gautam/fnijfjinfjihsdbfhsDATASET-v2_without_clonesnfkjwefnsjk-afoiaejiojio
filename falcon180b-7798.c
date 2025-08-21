//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_NAME 30
#define MAX_ITEMS 100

typedef struct{
    char name[MAX_NAME];
    float price;
    int quantity;
}Item;

typedef struct{
    char name[MAX_NAME];
    float total_cost;
    int total_items;
    Item items[MAX_ITEMS];
}Category;

Category create_category(char* name){
    Category cat;
    strcpy(cat.name,name);
    cat.total_cost=0;
    cat.total_items=0;
    return cat;
}

void add_item(Category* cat, char* name, float price, int quantity){
    Item item;
    strcpy(item.name,name);
    item.price=price;
    item.quantity=quantity;
    if(cat->total_items<MAX_ITEMS){
        strcpy(cat->items[cat->total_items].name,name);
        cat->items[cat->total_items].price=price;
        cat->items[cat->total_items].quantity=quantity;
        cat->total_cost+=price*quantity;
        cat->total_items++;
    }else{
        printf("Category is full\n");
    }
}

void display_category(Category cat){
    printf("Category Name: %s\n",cat.name);
    printf("Total Cost: $%.2f\n",cat.total_cost);
    printf("Total Items: %d\n",cat.total_items);
    printf("Items:\n");
    for(int i=0;i<cat.total_items;i++){
        printf("%s - $%.2f - %d\n",cat.items[i].name,cat.items[i].price,cat.items[i].quantity);
    }
}

int main(){
    Category groceries,electronics,clothing;
    groceries=create_category("Groceries");
    electronics=create_category("Electronics");
    clothing=create_category("Clothing");

    add_item(&groceries,"Milk",2.99,2);
    add_item(&groceries,"Bread",3.49,1);
    add_item(&groceries,"Eggs",1.99,1);
    add_item(&groceries,"Butter",4.99,1);

    add_item(&electronics,"Laptop",999.99,1);
    add_item(&electronics,"Phone",799.99,1);

    add_item(&clothing,"Shirt",19.99,2);
    add_item(&clothing,"Pants",29.99,1);

    display_category(groceries);
    display_category(electronics);
    display_category(clothing);

    return 0;
}