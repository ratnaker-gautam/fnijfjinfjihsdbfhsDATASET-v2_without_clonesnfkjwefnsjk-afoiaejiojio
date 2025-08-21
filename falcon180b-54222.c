//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3
#define MAX_ITEMS 10
#define MAX_PRICE 100

typedef struct {
    char name[20];
    int price;
} item_t;

item_t items[MAX_ITEMS] = {
    {"Coffee", 50},
    {"Tea", 30},
    {"Cake", 80},
    {"Sandwich", 60},
    {"Soda", 40},
    {"Juice", 70},
    {"Cookies", 25},
    {"Donut", 35},
    {"Pizza", 90},
    {"Burger", 75}
};

int total_price = 0;
int num_items = 0;

void *customer(void *arg) {
    int id = *(int *) arg;
    printf("Customer %d is ordering...\n", id);
    sleep(1);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].price <= MAX_PRICE) {
            total_price += items[i].price;
            printf("Customer %d ordered %s for $%d.\n", id, items[i].name, items[i].price);
            num_items++;
        }
    }

    printf("Customer %d finished ordering.\n", id);
    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3};

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, customer, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total price: $%d\n", total_price);
    printf("Number of items ordered: %d\n", num_items);

    return 0;
}