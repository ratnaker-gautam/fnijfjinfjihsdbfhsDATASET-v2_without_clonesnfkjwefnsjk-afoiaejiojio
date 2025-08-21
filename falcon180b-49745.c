//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_PRODUCTS 100
#define MAX_THREADS 10
#define MAX_NAME_LEN 50
#define MAX_PRICE 1000

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int quantity;
} product_t;

product_t products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, float price, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[num_products].name, name, MAX_NAME_LEN);
    products[num_products].price = price;
    products[num_products].quantity = quantity;

    num_products++;
}

int search_product(char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void* thread_func(void* arg) {
    int thread_id = (int) arg;
    char thread_name[MAX_NAME_LEN];
    snprintf(thread_name, MAX_NAME_LEN, "Thread %d", thread_id);

    pthread_setname_np(pthread_self(), thread_name);

    while (1) {
        int product_id = rand() % num_products;
        product_t* product = &products[product_id];

        float discount = (float) rand() / RAND_MAX;
        product->price -= product->price * discount;

        if (product->quantity <= 0) {
            printf("Thread %s: Out of stock for product '%s'\n", thread_name, product->name);
        } else {
            printf("Thread %s: Bought product '%s' for $%.2f (Discount: %.2f%%)\n",
                   thread_name, product->name, product->price, discount * 100);

            product->quantity--;
        }

        sleep(1);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    add_product("Apple", 1.00, 100);
    add_product("Banana", 0.50, 200);
    add_product("Cherry", 0.25, 300);

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*) i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}