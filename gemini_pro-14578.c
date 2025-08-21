//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: Linus Torvalds
#include <stdio.h> // using standard input and output
#include <math.h> // using mathematical functions

// Define constants
#define PI 3.14159265358979323846
#define E 2.71828182845904523536
#define MAX_FREQ 1000000 // Maximum frequency of the circuit (1MHz)

// Define circuit parameters
#define RESISTOR 1000 // Resistance of the resistor (1kOhm)
#define CAPACITOR 100e-6 // Capacitance of the capacitor (100uF)
#define INDUCTOR 100e-3 // Inductance of the inductor (100mH)
#define VOLTAGE_SOURCE 10 // Voltage source (10V)

// Function to calculate the impedance of a resistor
double resistor_impedance(double frequency) {
  return RESISTOR; // A resistor's impedance is purely resistive
}

// Function to calculate the impedance of a capacitor
double capacitor_impedance(double frequency) {
  return 1 / (2 * PI * frequency * CAPACITOR); // Capacitor's impedance is frequency-dependent
}

// Function to calculate the impedance of an inductor
double inductor_impedance(double frequency) {
  return 2 * PI * frequency * INDUCTOR; // Inductor's impedance is also frequency-dependent
}

// Function to calculate the total impedance of the circuit
double total_impedance(double frequency) {
  return resistor_impedance(frequency) + capacitor_impedance(frequency) + inductor_impedance(frequency);
}

// Function to calculate the current in the circuit
double current(double frequency) {
  return VOLTAGE_SOURCE / total_impedance(frequency);
}

// Function to print the output
void print_output(double frequency) {
  printf("Frequency: %.2f Hz\n", frequency);
  printf("Resistor Impedance: %.2f Ohm\n", resistor_impedance(frequency));
  printf("Capacitor Impedance: %.2f Ohm\n", capacitor_impedance(frequency));
  printf("Inductor Impedance: %.2f Ohm\n", inductor_impedance(frequency));
  printf("Total Impedance: %.2f Ohm\n", total_impedance(frequency));
  printf("Current: %.2f A\n", current(frequency));
}

// Main function
int main() {
  // Define frequency range
  double start_freq = 100; // Starting frequency (100Hz)
  double stop_freq = MAX_FREQ; // Stopping frequency (1MHz)
  double step_size = 100; // Step size (100Hz)

  // Loop through the frequency range
  for (double frequency = start_freq; frequency <= stop_freq; frequency += step_size) {
    print_output(frequency); // Print the output for each frequency
  }

  return 0; // Exit the program
}