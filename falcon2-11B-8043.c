//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

pthread_mutex_t mutex;
pthread_cond_t cond;

struct Product {
    char name[50];
    int quantity;
};

void *addProduct(void *arg) {
    struct Product *product = (struct Product *)arg;
    pthread_mutex_lock(&mutex);
    printf("Adding product: %s, quantity: %d\n", product->name, product->quantity);
    product->quantity++;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

void *removeProduct(void *arg) {
    struct Product *product = (struct Product *)arg;
    pthread_mutex_lock(&mutex);
    printf("Removing product: %s, quantity: %d\n", product->name, product->quantity);
    product->quantity--;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

void *getProductInfo(void *arg) {
    struct Product *product = (struct Product *)arg;
    pthread_mutex_lock(&mutex);
    printf("Getting product info: %s, quantity: %d\n", product->name, product->quantity);
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

int main() {
    pthread_t addThread, removeThread, getThread;

    struct Product product1 = {"Apple", 10};
    struct Product product2 = {"Orange", 5};
    struct Product product3 = {"Banana", 20};

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    pthread_create(&addThread, NULL, addProduct, &product1);
    pthread_create(&removeThread, NULL, removeProduct, &product2);
    pthread_create(&getThread, NULL, getProductInfo, &product3);

    pthread_join(addThread, NULL);
    pthread_join(removeThread, NULL);
    pthread_join(getThread, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}