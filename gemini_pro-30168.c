//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>

enum TuringMachineState {
  TuringMachineStarting,
  TuringMachineEntering,
  TuringMachineCalculating,
  TuringMachinePrinting
};

typedef struct TuringMachine {
  enum TuringMachineState state;
  int current_tape_position;
  double amount_borrowed;
  double annual_interest_rate;
  int loan_period;
  int months;
  double monthly_payment;
  int total_payments;
  double total_interest_paid;
} TuringMachine;

void TuringMachineStart(TuringMachine *machine) {
  machine->state = TuringMachineEntering;
  machine->current_tape_position = 0;
}

void TuringMachineEnterValues(TuringMachine *machine, double amount_borrowed, double annual_interest_rate, int loan_period) {
  assert(machine->state == TuringMachineEntering);
  machine->amount_borrowed = amount_borrowed;
  machine->annual_interest_rate = annual_interest_rate;
  machine->loan_period = loan_period;
  machine->current_tape_position++;
  machine->state = TuringMachineCalculating;
}

void TuringMachineCalculate(TuringMachine *machine) {
  assert(machine->state == TuringMachineCalculating);
  machine->months = machine->loan_period * 12;
  machine->monthly_payment = machine->amount_borrowed * (machine->annual_interest_rate / 1200) * (pow(1 + (machine->annual_interest_rate / 1200), machine->months) / (pow(1 + (machine->annual_interest_rate / 1200), machine->months) - 1));
  machine->total_payments = machine->months * machine->monthly_payment;
  machine->total_interest_paid = machine->total_payments - machine->amount_borrowed;
  machine->current_tape_position++;
  machine->state = TuringMachinePrinting;
}

void TuringMachinePrint(TuringMachine *machine) {
  assert(machine->state == TuringMachinePrinting);
  printf("Monthly payment: $%.2f\n", machine->monthly_payment);
  printf("Total payments: $%.2f\n", machine->total_payments);
  printf("Total interest paid: $%.2f\n", machine->total_interest_paid);
  machine->current_tape_position++;
  machine->state = TuringMachineStarting;
}

void TuringMachineRun(TuringMachine *machine) {
  while (machine->state != TuringMachineStarting) {
    switch (machine->state) {
      case TuringMachineEntering:
        TuringMachineEnterValues(machine, 200000, 0.05, 30);
        break;
      case TuringMachineCalculating:
        TuringMachineCalculate(machine);
        break;
      case TuringMachinePrinting:
        TuringMachinePrint(machine);
        break;
      default:
        assert(0);
    }
  }
}

int main() {
  TuringMachine machine;
  TuringMachineStart(&machine);
  TuringMachineRun(&machine);
  return 0;
}