//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <math.h>

// Define the constants
#define PMT_MAX_CHARACTERS 10
#define RATE_MAX_CHARACTERS 10
#define TERM_MAX_CHARACTERS 10

// Define the data types
typedef struct {
  char pmt[PMT_MAX_CHARACTERS];
  char rate[RATE_MAX_CHARACTERS];
  char term[TERM_MAX_CHARACTERS];
} Input;

typedef struct {
  double pmt;
  double rate;
  int term;
} Mortgage;

// Define the functions
void print_header();
Input get_input();
Mortgage calculate_mortgage(Input input);
void print_mortgage(Mortgage mortgage);

int main() {
  // Print the header
  print_header();

  // Get the input
  Input input = get_input();

  // Calculate the mortgage
  Mortgage mortgage = calculate_mortgage(input);

  // Print the mortgage
  print_mortgage(mortgage);

  return 0;
}

void print_header() {
  printf("Mortgage Calculator\n");
  printf("-------------------\n");
}

Input get_input() {
  Input input;

  // Get the payment amount
  printf("Enter the payment amount: ");
  scanf("%s", input.pmt);

  // Get the interest rate
  printf("Enter the interest rate: ");
  scanf("%s", input.rate);

  // Get the loan term
  printf("Enter the loan term: ");
  scanf("%s", input.term);

  return input;
}

Mortgage calculate_mortgage(Input input) {
  Mortgage mortgage;

  // Convert the input to doubles
  mortgage.pmt = atof(input.pmt);
  mortgage.rate = atof(input.rate) / 100;
  mortgage.term = atoi(input.term) * 12;

  // Calculate the monthly payment
  double numerator = mortgage.pmt * (pow(1 + mortgage.rate, mortgage.term) - 1);
  double denominator = mortgage.rate * pow(1 + mortgage.rate, mortgage.term);
  mortgage.pmt = numerator / denominator;

  return mortgage;
}

void print_mortgage(Mortgage mortgage) {
  printf("Monthly payment: $%.2f\n", mortgage.pmt);
}