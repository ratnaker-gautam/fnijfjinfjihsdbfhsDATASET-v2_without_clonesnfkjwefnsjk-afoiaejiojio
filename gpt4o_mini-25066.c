//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: medieval
#include <stdio.h>

// Function to calculate the knight's bravery level based on quests completed
float calculate_bravery(int quests_completed) {
    return quests_completed * 0.75; // Each quest adds 0.75 to bravery
}

// Function to calculate the required strength to defeat the dragon
int required_strength(int dragon_level) {
    return dragon_level * 10; // Dragon level multiplied by 10 gives required strength
}

// Function to simulate a quest
int embark_on_quest(int quest_number) {
    int success_rate = (quest_number % 3) + 2; // Quest success influenced by quest number
    return (success_rate > 3); // Returns 1 for success, 0 for failure
}

// Function to display the knight's final stats and the outcome
void display_final_result(int quests_completed, int dragon_level) {
    float bravery = calculate_bravery(quests_completed);
    int strength_needed = required_strength(dragon_level);

    printf("\nBravery Level: %.2f\n", bravery);
    printf("Strength Required to Defeat the Dragon: %d\n", strength_needed);

    if (bravery >= strength_needed) {
        printf("Victory! The knight rescues the princess!\n");
    } else {
        printf("Defeat! The knight must retreat and train more.\n");
    }
}

int main() {
    printf("======== Knight's Quests: A Math Adventure ========\n");
    printf("Brave knight, you embark on quests to rescue the captured princess!\n");

    int quests_completed = 0;
    int dragon_level = 7;  // Representing the level of the dragon to confront
    int max_quests = 5;

    for (int i = 1; i <= max_quests; i++) {
        printf("\nQuest %d: A mystical challenge awaits!\n", i);

        // Simulate embarking on a quest
        if (embark_on_quest(i)) {
            quests_completed++;
            printf("Quest %d completed successfully!\n", i);
        } else {
            printf("Quest %d failed. The knight must retreat and rethink.\n", i);
        }
    }

    // Display the knight's final stats and battle outcome
    display_final_result(quests_completed, dragon_level);

    printf("==================================================\n");
    return 0;
}