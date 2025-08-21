//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: retro
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_SIZE 50

typedef struct{
    int value;
    int weight;
}Item;

typedef struct{
    Item items[MAX_SIZE];
    int capacity;
    int n;
}Knapsack;

void initialize_knapsack(Knapsack* knapsack, int capacity){
    knapsack->capacity = capacity;
    knapsack->n = 0;
}

void add_item(Knapsack* knapsack, int value, int weight){
    if(knapsack->n == MAX_SIZE){
        printf("Knapsack is full\n");
        return;
    }

    Item item;
    item.value = value;
    item.weight = weight;

    knapsack->items[knapsack->n++] = item;
}

int get_value(Knapsack* knapsack, int capacity){
    if(knapsack->n == 0){
        printf("Knapsack is empty\n");
        return 0;
    }

    int value = 0;
    int i = knapsack->n - 1;

    while(i >= 0 && knapsack->items[i].weight <= capacity){
        value += knapsack->items[i].value;
        capacity -= knapsack->items[i].weight;
        i--;
    }

    return value;
}

void display_items(Knapsack* knapsack){
    printf("Items in the knapsack:\n");

    for(int i = 0; i < knapsack->n; i++){
        printf("%d: Value = %d, Weight = %d\n", i+1, knapsack->items[i].value, knapsack->items[i].weight);
    }
}

int main(){
    Knapsack knapsack;
    initialize_knapsack(&knapsack, 100);

    add_item(&knapsack, 50, 10);
    add_item(&knapsack, 100, 20);
    add_item(&knapsack, 200, 30);

    display_items(&knapsack);

    int capacity = 50;
    int value = get_value(&knapsack, capacity);

    printf("Maximum value that can be obtained from the knapsack with capacity %d is %d\n", capacity, value);

    return 0;
}