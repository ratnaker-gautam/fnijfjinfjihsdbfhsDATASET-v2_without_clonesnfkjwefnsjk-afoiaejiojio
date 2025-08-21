//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of drugs in the store
#define MAX_DRUGS 100

// Define the structure of a drug
typedef struct {
  char name[50];
  char description[100];
  int quantity;
  float price;
} Drug;

// Define the structure of the medical store
typedef struct {
  Drug drugs[MAX_DRUGS];
  int num_drugs;
} MedicalStore;

// Initialize the medical store
MedicalStore medical_store = {
  .num_drugs = 0
};

// Function to add a drug to the store
void add_drug(char *name, char *description, int quantity, float price) {
  // Check if the store is full
  if (medical_store.num_drugs == MAX_DRUGS) {
    printf("The medical store is full. Cannot add more drugs.\n");
    return;
  }

  // Add the drug to the store
  strcpy(medical_store.drugs[medical_store.num_drugs].name, name);
  strcpy(medical_store.drugs[medical_store.num_drugs].description, description);
  medical_store.drugs[medical_store.num_drugs].quantity = quantity;
  medical_store.drugs[medical_store.num_drugs].price = price;

  // Increment the number of drugs in the store
  medical_store.num_drugs++;
}

// Function to search for a drug in the store
Drug *search_drug(char *name) {
  // Iterate over the drugs in the store
  for (int i = 0; i < medical_store.num_drugs; i++) {
    // Check if the name of the drug matches the given name
    if (strcmp(medical_store.drugs[i].name, name) == 0) {
      // Return the drug if found
      return &medical_store.drugs[i];
    }
  }

  // Return NULL if the drug is not found
  return NULL;
}

// Function to sell a drug
void sell_drug(char *name, int quantity) {
  // Search for the drug in the store
  Drug *drug = search_drug(name);

  // Check if the drug was found
  if (drug == NULL) {
    printf("The drug %s was not found in the store.\n", name);
    return;
  }

  // Check if the quantity of the drug is sufficient
  if (drug->quantity < quantity) {
    printf("The quantity of the drug %s is insufficient. Only %d units are available.\n", name, drug->quantity);
    return;
  }

  // Sell the drug
  drug->quantity -= quantity;

  // Print the receipt
  printf("Receipt:\n");
  printf("Drug: %s\n", drug->name);
  printf("Quantity: %d\n", quantity);
  printf("Price: %.2f\n", drug->price);
  printf("Total: %.2f\n", drug->price * quantity);
}

// Function to print the inventory of the store
void print_inventory() {
  // Iterate over the drugs in the store
  for (int i = 0; i < medical_store.num_drugs; i++) {
    // Print the details of the drug
    printf("Drug: %s\n", medical_store.drugs[i].name);
    printf("Description: %s\n", medical_store.drugs[i].description);
    printf("Quantity: %d\n", medical_store.drugs[i].quantity);
    printf("Price: %.2f\n", medical_store.drugs[i].price);
    printf("\n");
  }
}

// Main function
int main() {
  // Add some drugs to the store
  add_drug("Paracetamol", "Pain reliever", 100, 10.0);
  add_drug("Ibuprofen", "Anti-inflammatory", 50, 15.0);
  add_drug("Aspirin", "Pain reliever", 25, 5.0);
  add_drug("Acetaminophen", "Pain reliever", 75, 7.5);
  add_drug("Codeine", "Opioid pain reliever", 20, 20.0);

  // Print the inventory of the store
  printf("Inventory of the medical store:\n");
  print_inventory();

  // Sell some drugs
  sell_drug("Paracetamol", 20);
  sell_drug("Ibuprofen", 10);
  sell_drug("Aspirin", 5);

  // Print the inventory of the store again
  printf("\nInventory of the medical store after selling some drugs:\n");
  print_inventory();

  return 0;
}