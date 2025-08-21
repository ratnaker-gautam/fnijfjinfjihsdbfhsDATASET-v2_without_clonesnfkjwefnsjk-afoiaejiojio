//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: retro
#include<stdio.h>
#include<string.h>

#define MAX_SIZE 100

struct product
{
    char name[50];
    int id;
    int quantity;
    float price;
};

struct warehouse
{
    char name[50];
    int id;
    struct product products[MAX_SIZE];
    int size;
};

void add_product(struct product* p, int id, char* name, int quantity, float price)
{
    strcpy(p->name, name);
    p->id = id;
    p->quantity = quantity;
    p->price = price;
}

void display_product(struct product p)
{
    printf("\nProduct ID: %d\n", p.id);
    printf("Product Name: %s\n", p.name);
    printf("Quantity: %d\n", p.quantity);
    printf("Price: $%.2f\n\n", p.price);
}

void add_warehouse(struct warehouse* w, char* name, int id)
{
    strcpy(w->name, name);
    w->id = id;
    w->size = 0;
}

void display_warehouse(struct warehouse w)
{
    printf("\nWarehouse ID: %d\n", w.id);
    printf("Warehouse Name: %s\n", w.name);
    printf("Number of Products: %d\n\n", w.size);
}

void add_to_warehouse(struct warehouse* w, struct product p)
{
    w->products[w->size] = p;
    w->size++;
}

void search_product(struct warehouse w, int id)
{
    int i;
    for(i=0; i<w.size; i++)
    {
        if(w.products[i].id == id)
        {
            display_product(w.products[i]);
        }
    }
}

int main()
{
    struct warehouse w1;
    add_warehouse(&w1, "Warehouse A", 101);

    struct product p1;
    add_product(&p1, 101, "Product A", 50, 10.50);
    add_to_warehouse(&w1, p1);

    struct product p2;
    add_product(&p2, 102, "Product B", 100, 5.25);
    add_to_warehouse(&w1, p2);

    display_warehouse(w1);

    search_product(w1, 101);

    return 0;
}