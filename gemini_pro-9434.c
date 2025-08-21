//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <pthread.h>
#include <semaphore.h>

// Define the maximum number of products in the inventory
#define MAX_PRODUCTS 100

// Define the maximum number of threads that can access the inventory concurrently
#define MAX_THREADS 10

// Define the semaphore that will be used to protect the inventory
sem_t inventory_semaphore;

// Define the structure that will represent a product in the inventory
typedef struct product {
  int id;
  char *name;
  int quantity;
  float price;
} product;

// Define the array that will store the products in the inventory
product inventory[MAX_PRODUCTS];

// Define the function that will be used to initialize the inventory
void initialize_inventory() {
  // Initialize the semaphore
  sem_init(&inventory_semaphore, 0, 1);

  // Add some products to the inventory
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    inventory[i].id = i;
    inventory[i].name = malloc(100);
    sprintf(inventory[i].name, "Product %d", i);
    inventory[i].quantity = rand() % 100;
    inventory[i].price = rand() % 100 + 1.0;
  }
}

// Define the function that will be used to add a product to the inventory
void add_product(product product) {
  // Acquire the semaphore
  sem_wait(&inventory_semaphore);

  // Add the product to the inventory
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (inventory[i].id == -1) {
      inventory[i] = product;
      break;
    }
  }

  // Release the semaphore
  sem_post(&inventory_semaphore);
}

// Define the function that will be used to remove a product from the inventory
void remove_product(int product_id) {
  // Acquire the semaphore
  sem_wait(&inventory_semaphore);

  // Remove the product from the inventory
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (inventory[i].id == product_id) {
      inventory[i].id = -1;
      break;
    }
  }

  // Release the semaphore
  sem_post(&inventory_semaphore);
}

// Define the function that will be used to get the product by id
product get_product(int product_id) {
  // Acquire the semaphore
  sem_wait(&inventory_semaphore);

  // Get the product from the inventory
  product product;
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (inventory[i].id == product_id) {
      product = inventory[i];
      break;
    }
  }

  // Release the semaphore
  sem_post(&inventory_semaphore);
  
  return product;
}

// Define the function that will be used to list all products
void list_products() {
  // Acquire the semaphore
  sem_wait(&inventory_semaphore);

  // List all products in the inventory
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    if (inventory[i].id != -1) {
      printf("Product ID: %d, Name: %s, Quantity: %d, Price: %f\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
  }

  // Release the semaphore
  sem_post(&inventory_semaphore);
}

// Define the function that will be used to run the inventory system
void run_inventory_system() {
  // Initialize the inventory
  initialize_inventory();

  // Create a pool of threads
  pthread_t threads[MAX_THREADS];

  // Create the threads
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_create(&threads[i], NULL, (void *(*)(void *))list_products, NULL);
  }

  // Join the threads
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }
}

// Define the main function
int main() {
  // Run the inventory system
  run_inventory_system();

  return 0;
}