//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <assert.h>

// Structure to hold the mortgage data
typedef struct {
  double principal;
  double interest_rate;
  int term;  // in years
  double payment;
  double total_interest;
} mortgage_data;

// Structure to hold the thread arguments
typedef struct {
  int tid;
  mortgage_data *data;
  double *result;
} thread_args;

// Function to calculate the monthly payment
double calculate_payment(mortgage_data *data) {
  double r = data->interest_rate / 1200;  // monthly interest rate
  double n = data->term * 12;           // number of monthly payments
  return (data->principal * r) / (1 - pow(1 + r, -n));
}

// Function to calculate the total interest paid
double calculate_total_interest(mortgage_data *data) {
  double payment = calculate_payment(data);
  return (payment * data->term * 12) - data->principal;
}

// Thread function to calculate the payment and total interest
void *thread_function(void *args) {
  thread_args *a = (thread_args *)args;

  // Calculate the payment and total interest
  a->data->payment = calculate_payment(a->data);
  a->data->total_interest = calculate_total_interest(a->data);

  // Store the results in the result array
  a->result[a->tid] = a->data->payment;

  // Return NULL to indicate success
  return NULL;
}

// Main function
int main() {
  // Get the input from the user
  double principal, interest_rate;
  int term;
  printf("Enter the principal: ");
  scanf("%lf", &principal);
  printf("Enter the interest rate (%%): ");
  scanf("%lf", &interest_rate);
  printf("Enter the term (years): ");
  scanf("%d", &term);

  // Create the mortgage data structure
  mortgage_data data = {
    .principal = principal,
    .interest_rate = interest_rate,
    .term = term,
  };

  // Create the thread arguments
  thread_args args[1];
  args[0].tid = 0;
  args[0].data = &data;
  args[0].result = malloc(sizeof(double));

  // Create the thread
  pthread_t thread;
  pthread_create(&thread, NULL, thread_function, (void *)&args[0]);

  // Wait for the thread to finish
  pthread_join(thread, NULL);

  // Print the results
  printf("Monthly payment: $%.2f\n", data.payment);
  printf("Total interest paid: $%.2f\n", data.total_interest);

  // Free the allocated memory
  free(args[0].result);

  return 0;
}