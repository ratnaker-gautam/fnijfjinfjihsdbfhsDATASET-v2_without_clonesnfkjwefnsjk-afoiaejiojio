//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
    char element[3];
    int atomicNumber;
    char symbol[3];
} element_t;

element_t elements[] = {
    {"H", 1, "H"},
    {"He", 2, "He"},
    {"Li", 3, "Li"},
    {"Be", 4, "Be"},
    {"B", 5, "B"},
    {"C", 6, "C"},
    {"N", 7, "N"},
    {"O", 8, "O"},
    {"F", 9, "F"},
    {"Ne", 10, "Ne"},
    {"Na", 11, "Na"},
    {"Mg", 12, "Mg"},
    {"Al", 13, "Al"},
    {"Si", 14, "Si"},
    {"P", 15, "P"},
    {"S", 16, "S"},
    {"Cl", 17, "Cl"},
    {"Ar", 18, "Ar"},
    {"K", 19, "K"},
    {"Ca", 20, "Ca"},
    {"Sc", 21, "Sc"},
    {"Ti", 22, "Ti"},
    {"V", 23, "V"},
    {"Cr", 24, "Cr"},
    {"Mn", 25, "Mn"},
    {"Fe", 26, "Fe"},
    {"Co", 27, "Co"},
    {"Ni", 28, "Ni"},
    {"Cu", 29, "Cu"},
    {"Zn", 30, "Zn"},
    {"Ga", 31, "Ga"},
    {"Ge", 32, "Ge"},
    {"As", 33, "As"},
    {"Se", 34, "Se"},
    {"Br", 35, "Br"},
    {"Kr", 36, "Kr"},
    {"Rb", 37, "Rb"},
    {"Sr", 38, "Sr"},
    {"Y", 39, "Y"},
    {"Zr", 40, "Zr"},
    {"Nb", 41, "Nb"},
    {"Mo", 42, "Mo"},
    {"Tc", 43, "Tc"},
    {"Ru", 44, "Ru"},
    {"Rh", 45, "Rh"},
    {"Pd", 46, "Pd"},
    {"Ag", 47, "Ag"},
    {"Cd", 48, "Cd"},
    {"In", 49, "In"},
    {"Sn", 50, "Sn"},
    {"Sb", 51, "Sb"},
    {"Te", 52, "Te"},
    {"I", 53, "I"},
    {"Xe", 54, "Xe"},
    {"Cs", 55, "Cs"},
    {"Ba", 56, "Ba"},
    {"La", 57, "La"},
    {"Ce", 58, "Ce"},
    {"Pr", 59, "Pr"},
    {"Nd", 60, "Nd"},
    {"Pm", 61, "Pm"},
    {"Sm", 62, "Sm"},
    {"Eu", 63, "Eu"},
    {"Gd", 64, "Gd"},
    {"Tb", 65, "Tb"},
    {"Dy", 66, "Dy"},
    {"Ho", 67, "Ho"},
    {"Er", 68, "Er"},
    {"Tm", 69, "Tm"},
    {"Yb", 70, "Yb"},
    {"Lu", 71, "Lu"},
    {"Hf", 72, "Hf"},
    {"Ta", 73, "Ta"},
    {"W", 74, "W"},
    {"Re", 75, "Re"},
    {"Os", 76, "Os"},
    {"Ir", 77, "Ir"},
    {"Pt", 78, "Pt"},
    {"Au", 79, "Au"},
    {"Hg", 80, "Hg"},
    {"Tl", 81, "Tl"},
    {"Pb", 82, "Pb"},
    {"Bi", 83, "Bi"},
    {"Po", 84, "Po"},
    {"At", 85, "At"},
    {"Rn", 86, "Rn"},
    {"Fr", 87, "Fr"},
    {"Ra", 88, "Ra"},
    {"Ac", 89, "Ac"},
    {"Th", 90, "Th"},
    {"Pa", 91, "Pa"},
    {"U", 92, "U"},
    {"Np", 93, "Np"},
    {"Pu", 94, "Pu"},
    {"Am", 95, "Am"},
    {"Cm", 96, "Cm"},
    {"Bk", 97, "Bk"},
    {"Cf", 98, "Cf"},
    {"Es", 99, "Es"},
    {"Fm", 100, "Fm"},
    {"Md", 101, "Md"},
    {"No", 102, "No"},
    {"Lr", 103, "Lr"},
};

void *thread(void *arg) {
    int index = *(int *)arg;
    printf("What is the atomic number of element %s?\n", elements[index].element);
    printf("Answer: %d\n", elements[index].atomicNumber);
    printf("What is the chemical symbol of element %s?\n", elements[index].symbol);
    printf("Answer: %s\n", elements[index].symbol);
    return NULL;
}

int main() {
    int num_threads = 10;
    pthread_t threads[num_threads];
    int thread_ids[num_threads];
    int i;

    for (i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread, (void *)&thread_ids[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}