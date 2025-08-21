//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: complete
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_ATOMIC_NUMBERS 1000
#define MAX_ATOM_NAME_LENGTH 50

struct atom {
    char name[MAX_ATOM_NAME_LENGTH];
    int atomicNumber;
};

struct atom* atoms[MAX_NUM_ATOMIC_NUMBERS];
int numAtoms = 0;

void addAtom(char* name, int atomicNumber) {
    if (numAtoms < MAX_NUM_ATOMIC_NUMBERS) {
        struct atom* newAtom = malloc(sizeof(struct atom));
        strcpy(newAtom->name, name);
        newAtom->atomicNumber = atomicNumber;
        atoms[numAtoms] = newAtom;
        numAtoms++;
    } else {
        fprintf(stderr, "Too many atoms added. Maximum limit reached.\n");
    }
}

void printAtoms() {
    for (int i = 0; i < numAtoms; i++) {
        struct atom* atom = atoms[i];
        printf("%s - Atomic Number: %d\n", atom->name, atom->atomicNumber);
    }
}

int main() {
    addAtom("Hydrogen", 1);
    addAtom("Helium", 2);
    addAtom("Lithium", 3);
    addAtom("Beryllium", 4);
    addAtom("Boron", 5);
    addAtom("Carbon", 6);
    addAtom("Nitrogen", 7);
    addAtom("Oxygen", 8);
    addAtom("Fluorine", 9);
    addAtom("Neon", 10);
    addAtom("Sodium", 11);
    addAtom("Magnesium", 12);
    addAtom("Aluminum", 13);
    addAtom("Silicon", 14);
    addAtom("Phosphorus", 15);
    addAtom("Sulfur", 16);
    addAtom("Chlorine", 17);
    addAtom("Argon", 18);
    addAtom("Potassium", 19);
    addAtom("Calcium", 20);
    addAtom("Scandium", 21);
    addAtom("Titanium", 22);
    addAtom("Vanadium", 23);
    addAtom("Chromium", 24);
    addAtom("Manganese", 25);
    addAtom("Iron", 26);
    addAtom("Cobalt", 27);
    addAtom("Nickel", 28);
    addAtom("Copper", 29);
    addAtom("Zinc", 30);
    addAtom("Gallium", 31);
    addAtom("Germanium", 32);
    addAtom("Arsenic", 33);
    addAtom("Selenium", 34);
    addAtom("Bromine", 35);
    addAtom("Krypton", 36);
    addAtom("Rubidium", 37);
    addAtom("Strontium", 38);
    addAtom("Yttrium", 39);
    addAtom("Zirconium", 40);
    addAtom("Niobium", 41);
    addAtom("Molybdenum", 42);
    addAtom("Technetium", 43);
    addAtom("Ruthenium", 44);
    addAtom("Rhodium", 45);
    addAtom("Palladium", 46);
    addAtom("Silver", 47);
    addAtom("Cadmium", 48);
    addAtom("Indium", 49);
    addAtom("Tin", 50);
    addAtom("Antimony", 51);
    addAtom("Tellurium", 52);
    addAtom("Iodine", 53);
    addAtom("Xenon", 54);
    addAtom("Cesium", 55);
    addAtom("Barium", 56);
    addAtom("Lanthanum", 57);
    addAtom("Cerium", 58);
    addAtom("Praseodymium", 59);
    addAtom("Neodymium", 60);
    addAtom("Promethium", 61);
    addAtom("Samarium", 62);
    addAtom("Europium", 63);
    addAtom("Gadolinium", 64);
    addAtom("Terbium", 65);
    addAtom("Dysprosium", 66);
    addAtom("Holmium", 67);
    addAtom("Erbium", 68);
    addAtom("Thulium", 69);
    addAtom("Ytterbium", 70);
    addAtom("Lutetium", 71);
    addAtom("Hafnium", 72);
    addAtom("Tantalum", 73);
    addAtom("Tungsten", 74);
    addAtom("Rhenium", 75);
    addAtom("Osmium", 76);
    addAtom("Iridium", 77);
    addAtom("Platinum", 78);
    addAtom("Gold", 79);
    addAtom("Mercury", 80);
    addAtom("Thallium", 81);
    addAtom("Lead", 82);
    addAtom("Bismuth", 83);
    addAtom("Polonium", 84);
    addAtom("Astatine", 85);
    addAtom("Radon", 86);
    addAtom("Francium", 87);
    addAtom("Radium", 88);
    addAtom("Actinium", 89);
    addAtom("Thorium", 90);
    addAtom("Protactinium", 91);
    addAtom("Uranium", 92);
    addAtom("Neptunium", 93);
    addAtom("Plutonium", 94);
    addAtom("Americium", 95);
    addAtom("Curium", 96);
    addAtom("Berkelium", 97);
    addAtom("Californium", 98);
    addAtom("Einsteinium", 99);
    addAtom("Fermium", 100);
    addAtom("Mendelevium", 101);
    addAtom("Nobelium", 102);
    addAtom("Lawrencium", 103);
    addAtom("Rutherfordium", 104);
    addAtom("Dubnium", 105);
    addAtom("Seaborgium", 106);
    addAtom("Bohrium", 107);
    addAtom("Hassium", 108);
    addAtom("Meitnerium", 109);
    addAtom("Darmstadtium", 110);
    addAtom("Roentgenium", 111);
    addAtom("Copernicium", 112);
    addAtom("Nihonium", 113);
    addAtom("Fluorine", 114);
    addAtom("Moscovium", 115);
    addAtom("Livermorium", 116);
    addAtom("Tennessine", 117);
    addAtom("Oganesson", 118);

    printAtoms();

    return 0;
}