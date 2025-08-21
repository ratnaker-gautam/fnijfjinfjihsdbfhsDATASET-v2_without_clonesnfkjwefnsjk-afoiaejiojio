//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define MAX_CLOTHES 3
#define MAX_LOCATIONS 3

// Structure to represent a fortune
typedef struct Fortune {
    char *fortuneText;
    char *clothing;
    char *location;
} Fortune;

// Function to display the fortune
void tellFortune(Fortune *fortune) {
    printf("As the sun sets and shadows dance in the twilight, your fortune is revealed:\n");
    printf("\"%s\"\n", fortune->fortuneText);
    printf("You shall don the robes of a %s,\n", fortune->clothing);
    printf("and your journey shall lead you to the %s.\n\n", fortune->location);
}

int main() {
    // Seed the random number generator
    srand((unsigned int)time(NULL));

    // Array of fortunes
    Fortune fortunes[MAX_FORTUNES] = {
        {"A great treasure awaits you, guarded by an ancient dragon.", "Wise Sorcerer", "Cursed Mountain"},
        {"A long-lost friend will seek you out beneath the stars.", "Valiant Knight", "Forgotten Cavern"},
        {"A raven will deliver news that changes your fate.", "Mysterious Wanderer", "Whispering Forest"},
        {"The winds of change will carry you to a distant land.", "Noble Baron", "Golden Bridge"},
        {"Beware of the shadows, for they harbor secrets untold.", "Cunning Thief", "Moonlit Den"},
        {"A journey from the heart will bring forth great love.", "Charming Bard", "Hallowed Halls"},
        {"A prophecy will unfold at the stroke of midnight.", "Ancient Oracle", "Timeworn Temple"},
        {"Your courage shall pave the way for the meek.", "Brave Paladin", "Windswept Plains"},
        {"An unexpected visitor shall arrive at your door.", "Gentle Healer", "Sapphire Cove"},
        {"You hold the key to unlock hidden paths ahead.", "Sage of the Ages", "Enchanted Meadow"}
    };

    // Array of clothing styles for fortune
    char *clothingOptions[MAX_CLOTHES] = {
        "Cloak of Wisdom",
        "Armor of Valor",
        "Drapery of Enchantment"
    };

    // Array of locations for fortune
    char *locationOptions[MAX_LOCATIONS] = {
        "Mysterious Realm",
        "Eternal Forest",
        "Secret Waterfall"
    };

    // Generate a random index for the fortune
    int fortuneIndex = rand() % MAX_FORTUNES;
    int clothingIndex = rand() % MAX_CLOTHES;
    int locationIndex = rand() % MAX_LOCATIONS;

    // Output the selected fortune
    tellFortune(&fortunes[fortuneIndex]);

    // Display additional clothing choice and location
    printf("Additionally, you may consider wearing the %s and venturing to the %s.\n", clothingOptions[clothingIndex], locationOptions[locationIndex]);

    printf("May fortune smile upon your endeavors!\n");
    return 0;
}