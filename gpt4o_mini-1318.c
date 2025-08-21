//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int beauty;
    int cost;
} Flower;

void sort_flowers(Flower *flowers, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if ((float)flowers[j].beauty / flowers[j].cost < (float)flowers[j + 1].beauty / flowers[j + 1].cost) {
                Flower temp = flowers[j];
                flowers[j] = flowers[j + 1];
                flowers[j + 1] = temp;
            }
        }
    }
}

void gather_flowers(Flower *flowers, int count, int budget, const char *lover) {
    int total_beauty = 0;
    printf("%s sets out to gather flowers...\n", lover);
    
    for (int i = 0; i < count; i++) {
        if (flowers[i].cost <= budget) {
            budget -= flowers[i].cost;
            total_beauty += flowers[i].beauty;
            printf("%s picked %s for %d gold coins, bringing beauty to %d.\n", lover, flowers[i].name, flowers[i].cost, total_beauty);
        } else {
            printf("%s couldn't afford %s costing %d.\n", lover, flowers[i].name, flowers[i].cost);
        }
    }
    
    printf("%s's total bouquet beauty is %d.\n\n", lover, total_beauty);
}

int main() {
    printf("In a magical land of love, two souls were destined to meet...\n\n");

    // List of flowers available in the meadows
    Flower flowers[] = {
        {"Roses", 10, 5},
        {"Tulips", 7, 3},
        {"Daisies", 5, 2},
        {"Lilies", 8, 4},
        {"Orchids", 12, 6}
    };

    int flower_count = sizeof(flowers) / sizeof(flowers[0]);

    // Sort flowers based on beauty/cost ratio
    sort_flowers(flowers, flower_count);
    
    // Lover's budgets
    int budget1 = 10; // Lover 1 budget
    int budget2 = 15; // Lover 2 budget

    // Each lover gathers flowers
    gather_flowers(flowers, flower_count, budget1, "Alice");
    gather_flowers(flowers, flower_count, budget2, "Bob");
    
    printf("Finally, with their collected flowers, Alice and Bob meet under the starlit sky...\n");
    printf("They exchange beautiful flowers, representing their love and devotion to one another.\n");
    
    return 0;
}