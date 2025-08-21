//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_FLOWERS 1000

typedef struct {
    char name[30];
    double growth_rate; // Growth rate per day
    double height;      // Current height
} Flower;

void initialize_flower(Flower *flower, const char *name, double growth_rate) {
    strncpy(flower->name, name, sizeof(flower->name));
    flower->growth_rate = growth_rate;
    flower->height = 0.0; // Start at a height of 0 cm
}

void simulate_growth(Flower *flower, int days) {
    flower->height += flower->growth_rate * days;
}

void display_flower_stats(const Flower *flowers, int count) {
    printf("\nFlower Growth Statistics:\n");
    printf("-----------------------------------------\n");
    printf("%-30s | %-15s\n", "Flower Name", "Height (cm)");
    printf("-----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s | %-15.2f\n", flowers[i].name, flowers[i].height);
    }
    printf("-----------------------------------------\n");
}

void calculate_average_height(const Flower *flowers, int count) {
    double total_height = 0.0;
    for (int i = 0; i < count; i++) {
        total_height += flowers[i].height;
    }
    double average_height = total_height / count;
    printf("Average Height of Flowers: %.2f cm\n", average_height);
}

void generate_random_flowers(Flower *flowers, int count) {
    const char *flower_names[] = {
        "Rose", "Tulip", "Sunflower", "Daisy", "Lily", 
        "Chrysanthemum", "Orchid", "Peony", "Marigold", "Hydrangea"
    };
  
    for (int i = 0; i < count; i++) {
        const char *name = flower_names[rand() % (sizeof(flower_names) / sizeof(flower_names[0]))];
        double growth_rate = (rand() % 100 + 1) / 100.0; // Growth rate between 0.01 to 1.0 cm/day
        initialize_flower(&flowers[i], name, growth_rate);
    }
}

int main() {
    srand(time(NULL)); // Seed the random generator
    Flower flowers[MAX_FLOWERS];
    int flower_count = 10;  // We start with 10 flowers for simplicity
  
    generate_random_flowers(flowers, flower_count);
  
    int days_to_simulate = 30; // Simulate growth over 30 days
    for (int day = 1; day <= days_to_simulate; day++) {
        for (int i = 0; i < flower_count; i++) {
            simulate_growth(&flowers[i], 1); // Grow each flower by 1 day
        }
    }

    display_flower_stats(flowers, flower_count);
    calculate_average_height(flowers, flower_count);

    return 0;
}