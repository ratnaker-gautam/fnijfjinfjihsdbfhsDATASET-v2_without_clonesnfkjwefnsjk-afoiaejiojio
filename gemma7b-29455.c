//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the circuit simulator function
void circuit_simulator(int);

int main()
{
  // Sherlock Holmes has a mystery to solve
  circuit_simulator(1);
  circuit_simulator(2);
  circuit_simulator(3);

  return 0;
}

void circuit_simulator(int case_number)
{
  // Case 1: The Electric Lady's Teapot
  if (case_number == 1)
  {
    // Define the circuit components
    double resistance = 2.2;
    double capacitance = 0.001;
    double voltage = 12.0;

    // Calculate the circuit parameters
    double current = voltage / resistance;
    double charge = capacitance * voltage;

    // Print the results
    printf("Case 1: Electric Lady's Teapot\n");
    printf("Resistance: %.2f ohms\n", resistance);
    printf("Capacitance: %.3f farads\n", capacitance);
    printf("Voltage: %.2f volts\n", voltage);
    printf("Current: %.2f amps\n", current);
    printf("Charge: %.3f coulombs\n", charge);
  }

  // Case 2: The Phantom Bridge
  else if (case_number == 2)
  {
    // Define the circuit components
    double resistance1 = 3.0;
    double resistance2 = 4.0;
    double capacitance = 0.002;
    double voltage = 24.0;

    // Calculate the circuit parameters
    double current1 = voltage / resistance1;
    double current2 = voltage / resistance2;
    double charge = capacitance * voltage;

    // Print the results
    printf("Case 2: Phantom Bridge\n");
    printf("Resistance 1: %.2f ohms\n", resistance1);
    printf("Resistance 2: %.2f ohms\n", resistance2);
    printf("Capacitance: %.3f farads\n", capacitance);
    printf("Voltage: %.2f volts\n", voltage);
    printf("Current 1: %.2f amps\n", current1);
    printf("Current 2: %.2f amps\n", current2);
    printf("Charge: %.3f coulombs\n", charge);
  }

  // Case 3: The Twisted Switch
  else if (case_number == 3)
  {
    // Define the circuit components
    double resistance = 1.5;
    double capacitance = 0.003;
    double voltage = 16.0;

    // Calculate the circuit parameters
    double current = voltage / resistance;
    double charge = capacitance * voltage;

    // Print the results
    printf("Case 3: Twisted Switch\n");
    printf("Resistance: %.2f ohms\n", resistance);
    printf("Capacitance: %.3f farads\n", capacitance);
    printf("Voltage: %.2f volts\n", voltage);
    printf("Current: %.2f amps\n", current);
    printf("Charge: %.3f coulombs\n", charge);
  }
}