//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[20];
    int quantity;
    int price;
} product;

typedef struct {
    product item[MAX_SIZE];
    int count;
} warehouse;

void add_product(warehouse* wh, char* name, int quantity, int price) {
    int i;
    for(i=0;i<wh->count;i++) {
        if(strcmp(wh->item[i].name,name)==0) {
            wh->item[i].quantity += quantity;
            return;
        }
    }
    wh->item[i].name[0] = '\0';
    strcpy(wh->item[i].name,name);
    wh->item[i].quantity = quantity;
    wh->item[i].price = price;
    wh->count++;
}

void remove_product(warehouse* wh, char* name) {
    int i;
    for(i=0;i<wh->count;i++) {
        if(strcmp(wh->item[i].name,name)==0) {
            wh->item[i].name[0] = '\0';
            wh->count--;
            return;
        }
    }
}

void print_warehouse(warehouse* wh) {
    int i;
    for(i=0;i<wh->count;i++) {
        printf("%s %d %d\n",wh->item[i].name,wh->item[i].quantity,wh->item[i].price);
    }
}

int main() {
    warehouse wh;
    wh.count = 0;
    add_product(&wh,"Apple",10,5);
    add_product(&wh,"Banana",5,3);
    add_product(&wh,"Cherry",15,7);
    print_warehouse(&wh);
    remove_product(&wh,"Banana");
    print_warehouse(&wh);
    return 0;
}