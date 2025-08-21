//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MATERIALS 100
#define MAX_NAME_LENGTH 50
#define MAX_DATA_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    double mass;    // in grams
    double volume;  // in cubic centimeters
} Material;

void calculateAverageDensity(Material materials[], int count);
void loadMaterials(const char *filename, Material materials[], int *count);
void displayMaterials(const Material materials[], int count);

int main() {
    Material materials[MAX_MATERIALS];
    int count = 0;

    const char *filename = "materials.txt"; 

    loadMaterials(filename, materials, &count);
    displayMaterials(materials, count);
    calculateAverageDensity(materials, count);

    return 0;
}

void loadMaterials(const char *filename, Material materials[], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fscanf(file, "%49s %lf %lf", materials[*count].name,
                  &materials[*count].mass, &materials[*count].volume) == 3) {
        (*count)++;
        if (*count >= MAX_MATERIALS) {
            fprintf(stderr, "Maximum number of materials reached.\n");
            break;
        }
    }

    fclose(file);
}

void displayMaterials(const Material materials[], int count) {
    printf("Materials Data:\n");
    printf("%-20s %-10s %-10s\n", "Material Name", "Mass (g)", "Volume (cm³)");
    printf("-----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-10.2f %-10.2f\n", materials[i].name, materials[i].mass, materials[i].volume);
    }
}

void calculateAverageDensity(Material materials[], int count) {
    if (count == 0) {
        fprintf(stderr, "No materials loaded, cannot calculate density.\n");
        return;
    }

    double totalDensity = 0.0;
    for (int i = 0; i < count; i++) {
        if (materials[i].volume > 0) {
            double density = materials[i].mass / materials[i].volume; // Density = Mass / Volume
            printf("Density of %s: %.2f g/cm³\n", materials[i].name, density);
            totalDensity += density;
        } else {
            printf("Volume of %s is zero, density cannot be calculated.\n", materials[i].name);
        }
    }
    
    double averageDensity = totalDensity / count;
    printf("Average Density of all materials: %.2f g/cm³\n", averageDensity);
}