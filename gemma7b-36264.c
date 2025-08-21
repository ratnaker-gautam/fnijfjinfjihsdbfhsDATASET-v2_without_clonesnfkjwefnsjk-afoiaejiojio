//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: modular
#include <stdio.h>
#include <math.h>

#define SAMPLE_TIME 1000
#define NUMBER_OF_CIRcuits 2

typedef struct Circuit
{
  double resistance;
  double capacitance;
  double inductance;
  double voltage;
  double current;
} Circuit;

void simulate_circuit(Circuit *circuit)
{
  double time = 0;
  double time_step = 0.01;
  double voltage_source = circuit->voltage;
  double current_source = circuit->current;

  while (time < SAMPLE_TIME)
  {
    // Calculate the voltage across the circuit
    double voltage = voltage_source * (1 - exp(-time_step * circuit->resistance / circuit->capacitance));

    // Calculate the current flowing through the circuit
    double current = voltage / circuit->resistance;

    // Update the circuit's voltage and current
    circuit->voltage = voltage;
    circuit->current = current;

    time += time_step;
  }
}

int main()
{
  Circuit circuits[NUMBER_OF_CIRcuits];

  // Create two circuits
  circuits[0].resistance = 10;
  circuits[0].capacitance = 1000;
  circuits[0].inductance = 0;
  circuits[0].voltage = 12;
  circuits[0].current = 0;

  circuits[1].resistance = 20;
  circuits[1].capacitance = 2000;
  circuits[1].inductance = 0.5;
  circuits[1].voltage = 16;
  circuits[1].current = 0;

  // Simulate each circuit
  for (int i = 0; i < NUMBER_OF_CIRcuits; i++)
  {
    simulate_circuit(&circuits[i]);
  }

  // Print the results
  for (int i = 0; i < NUMBER_OF_CIRcuits; i++)
  {
    printf("Circuit %d:\n", i + 1);
    printf("  Voltage: %.2f V\n", circuits[i].voltage);
    printf("  Current: %.2f A\n", circuits[i].current);
  }

  return 0;
}