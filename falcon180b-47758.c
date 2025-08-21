//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Cryptic
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define MAX 100

struct warehouse{
    char name[20];
    int id;
    char address[50];
    char city[20];
    char state[20];
    char country[20];
    char contact[20];
    char email[30];
    struct product{
        char name[20];
        int quantity;
        float price;
    }p[10];
    int n;
};

void addWarehouse(struct warehouse *w){
    strcpy(w->name,"");
    w->id=0;
    strcpy(w->address,"");
    strcpy(w->city,"");
    strcpy(w->state,"");
    strcpy(w->country,"");
    strcpy(w->contact,"");
    strcpy(w->email,"");
    w->n=0;
}

void addProduct(struct warehouse *w){
    strcpy(w->p[w->n].name,"");
    w->p[w->n].quantity=0;
    w->p[w->n].price=0.0;
    w->n++;
}

void displayWarehouse(struct warehouse w){
    printf("\nWarehouse ID: %d\n",w.id);
    printf("Warehouse Name: %s\n",w.name);
    printf("Address: %s\n",w.address);
    printf("City: %s\n",w.city);
    printf("State: %s\n",w.state);
    printf("Country: %s\n",w.country);
    printf("Contact: %s\n",w.contact);
    printf("Email: %s\n",w.email);
    printf("\nProduct Details:\n");
    for(int i=0;i<w.n;i++){
        printf("Product ID: %d\n",i+1);
        printf("Product Name: %s\n",w.p[i].name);
        printf("Quantity: %d\n",w.p[i].quantity);
        printf("Price: %.2f\n\n",w.p[i].price);
    }
}

int main(){
    struct warehouse w;
    addWarehouse(&w);
    addProduct(&w);
    displayWarehouse(w);
    return 0;
}