//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct element {
    char symbol[2];
    int atomicNumber;
    int massNumber;
    char name[30];
};

int main() {
    // Create an array of elements
    struct element elements[] = {
        {"H", 1, 1, "Hydrogen"},
        {"He", 2, 4, "Helium"},
        {"Li", 3, 7, "Lithium"},
        {"Be", 4, 9, "Beryllium"},
        {"B", 5, 11, "Boron"},
        {"C", 6, 12, "Carbon"},
        {"N", 7, 14, "Nitrogen"},
        {"O", 8, 16, "Oxygen"},
        {"F", 9, 19, "Fluorine"},
        {"Ne", 10, 20, "Neon"},
        {"Na", 11, 23, "Sodium"},
        {"Mg", 12, 24, "Magnesium"},
        {"Al", 13, 27, "Aluminum"},
        {"Si", 14, 28, "Silicon"},
        {"P", 15, 31, "Phosphorus"},
        {"S", 16, 32, "Sulfur"},
        {"Cl", 17, 35, "Chlorine"},
        {"Ar", 18, 39, "Argon"},
        {"K", 19, 39, "Potassium"},
        {"Ca", 20, 40, "Calcium"},
        {"Sc", 21, 44, "Scandium"},
        {"Ti", 22, 48, "Titanium"},
        {"V", 23, 50, "Vanadium"},
        {"Cr", 24, 52, "Chromium"},
        {"Mn", 25, 55, "Manganese"},
        {"Fe", 26, 56, "Iron"},
        {"Co", 27, 58, "Cobalt"},
        {"Ni", 28, 58, "Nickel"},
        {"Cu", 29, 63, "Copper"},
        {"Zn", 30, 65, "Zinc"},
        {"Ga", 31, 69, "Gallium"},
        {"Ge", 32, 72, "Germanium"},
        {"As", 33, 74, "Arsenic"},
        {"Se", 34, 78, "Selenium"},
        {"Br", 35, 79, "Bromine"},
        {"Kr", 36, 83, "Krypton"},
        {"Rb", 37, 85, "Rubidium"},
        {"Sr", 38, 87, "Strontium"},
        {"Y", 39, 88, "Yttrium"},
        {"Zr", 40, 91, "Zirconium"},
        {"Nb", 41, 92, "Niobium"},
        {"Mo", 42, 96, "Molybdenum"},
        {"Tc", 43, 98, "Technetium"},
        {"Ru", 44, 101, "Ruthenium"},
        {"Rh", 45, 103, "Rhodium"},
        {"Pd", 46, 106, "Palladium"},
        {"Ag", 47, 107, "Silver"},
        {"Cd", 48, 112, "Cadmium"},
        {"In", 49, 114, "Indium"},
        {"Sn", 50, 118, "Tin"},
        {"Sb", 51, 121, "Antimony"},
        {"Te", 52, 126, "Tellurium"},
        {"I", 53, 127, "Iodine"},
        {"Xe", 54, 131, "Xenon"},
        {"Cs", 55, 132, "Cesium"},
        {"Ba", 56, 137, "Barium"},
        {"La", 57, 138, "Lanthanum"},
        {"Ce", 58, 140, "Cerium"},
        {"Pr", 59, 140, "Praseodymium"},
        {"Nd", 60, 144, "Neodymium"},
        {"Pm", 61, 145, "Promethium"},
        {"Sm", 62, 150, "Samarium"},
        {"Eu", 63, 151, "Europium"},
        {"Gd", 64, 157, "Gadolinium"},
        {"Tb", 65, 158, "Terbium"},
        {"Dy", 66, 162, "Dysprosium"},
        {"Ho", 67, 164, "Holmium"},
        {"Er", 68, 167, "Erbium"},
        {"Tm", 69, 169, "Thulium"},
        {"Yb", 70, 173, "Ytterbium"},
        {"Lu", 71, 174, "Lutetium"},
        {"Hf", 72, 178, "Hafnium"},
        {"Ta", 73, 180, "Tantalum"},
        {"W", 74, 183, "Tungsten"},
        {"Re", 75, 186, "Rhenium"},
        {"Os", 76, 190, "Osmium"},
        {"Ir", 77, 192, "Iridium"},
        {"Pt", 78, 195, "Platinum"},
        {"Au", 79, 196, "Gold"},
        {"Hg", 80, 200, "Mercury"},
        {"Tl", 81, 204, "Thallium"},
        {"Pb", 82, 207, "Lead"},
        {"Bi", 83, 208, "Bismuth"},
        {"Po", 84, 209, "Polonium"},
        {"At", 85, 210, "Astatine"},
        {"Rn", 86, 222, "Radon"},
        {"Fr", 87, 223, "Francium"},
        {"Ra", 88, 226, "Radium"},
        {"Ac", 89, 227, "Actinium"},
        {"Th", 90, 232, "Thorium"},
        {"Pa", 91, 231, "Protactinium"},
        {"U", 92, 238, "Uranium"},
        {"Np", 93, 237, "Neptunium"},
        {"Pu", 94, 244, "Plutonium"},
        {"Am", 95, 243, "Americium"},
        {"Cm", 96, 247, "Curium"},
        {"Bk", 97, 247, "Berkelium"},
        {"Cf", 98, 251, "Californium"},
        {"Es", 99, 252, "Einsteinium"},
        {"Fm", 100, 257, "Fermium"},
        {"Md", 101, 258, "Mendelevium"},
        {"No", 102, 259, "Nobelium"},
        {"Lr", 103, 262, "Lawrencium"},
        {"Rf", 104, 267, "Rutherfordium"},
        {"Db", 105, 268, "Dubnium"},
        {"Sg", 106, 271, "Seaborgium"},
        {"Bh", 107, 272, "Bohrium"},
        {"Hs", 108, 277, "Hassium"},
        {"Mt", 109, 278, "Meitnerium"},
        {"Ds", 110, 281, "Darmstadtium"},
        {"Rg", 111, 281, "Roentgenium"},
        {"Cn", 112, 285, "Copernicium"},
        {"Nh", 113, 286, "Nihonium"},
        {"Fl", 114, 289, "Flerovium"},
        {"Mc", 115, 289, "Moscovium"},
        {"Lv", 116, 293, "Livermorium"},
        {"Ts", 117, 294, "Tennessine"},
        {"Og", 118, 294, "Oganesson"},
    };

    // Set up the random number generator
    srand(time(NULL));

    // Generate a random element and its properties
    int randomIndex = rand() % 118;
    struct element randomElement = elements[randomIndex];

    // Display the properties of the random element
    printf("Random Element: %s\n", randomElement.symbol);
    printf("Atomic Number: %d\n", randomElement.atomicNumber);
    printf("Mass Number: %d\n", randomElement.massNumber);
    printf("Name: %s\n\n", randomElement.name);

    return 0;
}