//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: curious
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

struct product{
    int id;
    char name[20];
    int quantity;
    float price;
};

struct warehouse{
    char name[20];
    struct product products[MAX];
    int num_products;
};

void add_product(struct warehouse *w, struct product p){
    w->products[w->num_products++] = p;
}

void print_warehouse(struct warehouse w){
    printf("\nWarehouse Name: %s\n", w.name);
    printf("Number of Products: %d\n", w.num_products);
    printf("Product ID\tProduct Name\tQuantity\tPrice\n");
    for(int i=0;i<w.num_products;i++){
        printf("%d\t%s\t%d\t%.2f\n", w.products[i].id, w.products[i].name, w.products[i].quantity, w.products[i].price);
    }
}

int main(){
    struct warehouse w1, w2;
    strcpy(w1.name, "Warehouse 1");
    strcpy(w2.name, "Warehouse 2");

    struct product p1, p2, p3, p4, p5;

    p1.id = 1;
    strcpy(p1.name, "Product 1");
    p1.quantity = 10;
    p1.price = 5.00;

    p2.id = 2;
    strcpy(p2.name, "Product 2");
    p2.quantity = 20;
    p2.price = 10.00;

    p3.id = 3;
    strcpy(p3.name, "Product 3");
    p3.quantity = 30;
    p3.price = 15.00;

    p4.id = 4;
    strcpy(p4.name, "Product 4");
    p4.quantity = 40;
    p4.price = 20.00;

    p5.id = 5;
    strcpy(p5.name, "Product 5");
    p5.quantity = 50;
    p5.price = 25.00;

    add_product(&w1, p1);
    add_product(&w1, p2);
    add_product(&w1, p3);

    add_product(&w2, p4);
    add_product(&w2, p5);

    print_warehouse(w1);
    print_warehouse(w2);

    return 0;
}