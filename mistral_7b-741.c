//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

typedef struct {
    float x;
    float y;
    float z;
} position;

typedef struct {
    char name[20];
    int strength;
    int agility;
    int intelligence;
} alien;

typedef struct {
    alien aliens[10];
    int num_aliens;
} invasion;

void generate_aliens(invasion *invasion) {
    srand(time(NULL));
    for (int i = 0; i < invasion->num_aliens; i++) {
        strcpy(invasion->aliens[i].name, "Alien #");
        int random_number = rand() % 3 + 1;
        switch (random_number) {
            case 1:
                strcat(invasion->aliens[i].name, " Blob");
                invasion->aliens[i].strength = 5;
                invasion->aliens[i].agility = 3;
                invasion->aliens[i].intelligence = 2;
                break;
            case 2:
                strcat(invasion->aliens[i].name, " Zorgon");
                invasion->aliens[i].strength = 8;
                invasion->aliens[i].agility = 7;
                invasion->aliens[i].intelligence = 5;
                break;
            case 3:
                strcat(invasion->aliens[i].name, " Xenu");
                invasion->aliens[i].strength = 10;
                invasion->aliens[i].agility = 9;
                invasion->aliens[i].intelligence = 8;
                break;
        }
    }
}

void calculate_invasion_probability(invasion *invasion) {
    float total_strength = 0;
    float total_agility = 0;
    float total_intelligence = 0;
    for (int i = 0; i < invasion->num_aliens; i++) {
        total_strength += invasion->aliens[i].strength;
        total_agility += invasion->aliens[i].agility;
        total_intelligence += invasion->aliens[i].intelligence;
    }

    float average_strength = total_strength / invasion->num_aliens;
    float average_agility = total_agility / invasion->num_aliens;
    float average_intelligence = total_intelligence / invasion->num_aliens;

    float probability = pow(average_strength, 2) * pow(average_agility, 2) * pow(average_intelligence, 2);
    printf("The probability of invasion is: %.2f\n", probability);
}

int main() {
    invasion invasion;
    invasion.num_aliens = 5;
    generate_aliens(&invasion);
    calculate_invasion_probability(&invasion);
    return 0;
}