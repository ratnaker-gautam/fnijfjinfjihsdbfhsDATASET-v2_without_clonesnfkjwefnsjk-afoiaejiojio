//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *name;
    float value; // Represents the warmth of her love
    float weight; // Represents the distance of her heart
} Gift;

int compareGifts(const void *a, const void *b) {
    Gift *giftA = (Gift *)a;
    Gift *giftB = (Gift *)b;
    float ratioA = giftA->value / giftA->weight;
    float ratioB = giftB->value / giftB->weight;
    return (ratioA < ratioB) - (ratioA > ratioB); // Comparison based on value-to-weight ratio
}

void romanticGifts(Gift gifts[], int numGifts, float capacity) {
    qsort(gifts, numGifts, sizeof(Gift), compareGifts);
    
    float totalValue = 0.0;
    float totalWeight = 0.0;

    printf("Let the pursuit of love begin!... 🌹\n");
    printf("Gifts Selected for My Beloved:\n");

    for (int i = numGifts - 1; i >= 0; i--) { // Start from the best gift
        if (gifts[i].weight + totalWeight <= capacity) {
            totalWeight += gifts[i].weight;
            totalValue += gifts[i].value;
            printf("- %s (Weight: %.2f, Love Value: %.2f)\n", gifts[i].name, gifts[i].weight, gifts[i].value);
        }
    }

    printf("Total Weight of Gifts: %.2f\n", totalWeight);
    printf("Total Love Value of Gifts: %.2f\n", totalValue);
}

int main() {
    // A collection of gifts representing the treasures of love
    Gift gifts[] = {
        {"A bouquet of roses", 80.0, 10.0},
        {"A heart-shaped locket", 70.0, 5.0},
        {"A charming poem", 60.0, 2.0},
        {"A candlelit dinner", 90.0, 15.0},
        {"A handwritten letter", 50.0, 1.0},
        {"A day at the beach", 85.0, 20.0},
        {"A starry sky watch", 75.0, 12.0},
    };

    int numGifts = sizeof(gifts) / sizeof(gifts[0]);
    float maxWeightCapacity = 25.0; // The distance one can travel to win love

    romanticGifts(gifts, numGifts, maxWeightCapacity);

    printf("Every love story is beautiful, but ours is my favorite...\n");

    return 0;
}