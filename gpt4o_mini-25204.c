//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_CONNECTIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float resistance; // Ohms
} Resistor;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float capacitance; // Farads
} Capacitor;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float inductance; // Henrys
} Inductor;

typedef struct {
    Resistor resistors[MAX_COMPONENTS];
    Capacitor capacitors[MAX_COMPONENTS];
    Inductor inductors[MAX_COMPONENTS];
    int r_count, c_count, l_count;
} Circuit;

void add_resistor(Circuit *circuit, char *name, float resistance) {
    if (circuit->r_count < MAX_COMPONENTS) {
        strcpy(circuit->resistors[circuit->r_count].name, name);
        circuit->resistors[circuit->r_count].resistance = resistance;
        circuit->r_count++;
        printf("Resistor \"%s\" with resistance %.2f Ohms has been added! Yeehaw!\n", name, resistance);
    } else {
        printf("Can't add more resistors, we're out of space! It's a resistor-log jam!\n");
    }
}

void add_capacitor(Circuit *circuit, char *name, float capacitance) {
    if (circuit->c_count < MAX_COMPONENTS) {
        strcpy(circuit->capacitors[circuit->c_count].name, name);
        circuit->capacitors[circuit->c_count].capacitance = capacitance;
        circuit->c_count++;
        printf("Capacitor \"%s\" with capacitance %.2f Farads has been added! Charge up!\n", name, capacitance);
    } else {
        printf("Can't add more capacitors, storage is full! Feeling charged and frustrated!\n");
    }
}

void add_inductor(Circuit *circuit, char *name, float inductance) {
    if (circuit->l_count < MAX_COMPONENTS) {
        strcpy(circuit->inductors[circuit->l_count].name, name);
        circuit->inductors[circuit->l_count].inductance = inductance;
        circuit->l_count++;
        printf("Inductor \"%s\" with inductance %.2f Henrys added! Keep it in the loop!\n", name, inductance);
    } else {
        printf("Can't add more inductors, we're maxed out! No more loops allowed!\n");
    }
}

void simulate_ocean_of_circuits(Circuit *circuit) {
    float total_resistance = 0;
    for (int i = 0; i < circuit->r_count; i++) {
        total_resistance += circuit->resistors[i].resistance;
    }
    printf("\nTotal Resistance in the Circuit: %.2f Ohms\n", total_resistance);

    float total_capacitance = 0;
    for (int i = 0; i < circuit->c_count; i++) {
        total_capacitance += circuit->capacitors[i].capacitance;
    }
    printf("Total Capacitance in the Circuit: %.2f Farads\n", total_capacitance);

    float total_inductance = 0;
    for (int i = 0; i < circuit->l_count; i++) {
        total_inductance += circuit->inductors[i].inductance;
    }
    printf("Total Inductance in the Circuit: %.2f Henrys\n", total_inductance);

    printf("Day after day, electrons keep flowing... Wait, why are they all charged? Oh no, it's a shocker!\n");
}

int main() {
    Circuit myCircuit;
    myCircuit.r_count = 0;
    myCircuit.c_count = 0;
    myCircuit.l_count = 0;

    printf("Welcome to the Wacky World of Circuit Simulation!\n");

    add_resistor(&myCircuit, "R1", 100.0);
    add_resistor(&myCircuit, "R2", 200.0);
    add_capacitor(&myCircuit, "C1", 0.00001);
    add_capacitor(&myCircuit, "C2", 0.00002);
    add_inductor(&myCircuit, "L1", 0.5);
    
    printf("Let’s see what our circuit is made of!\n");
    simulate_ocean_of_circuits(&myCircuit);

    printf("Well, that's enough electrical madness for one day! Remember, don't let your circuits get shocked!\n");

    return 0;
}