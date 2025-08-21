//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEMPERATURE 40.0
#define MIN_TEMPERATURE 15.0

void display_welcome_message() {
    printf("==================================================================\n");
    printf("             Welcome to the Temperature Monitor 3000!\n");
    printf("                Where every degree counts like your ex!\n");
    printf("==================================================================\n");
}

float generate_random_temperature() {
    return (float)(rand() % (int)(MAX_TEMPERATURE * 10 - MIN_TEMPERATURE * 10) + MIN_TEMPERATURE * 10) / 10.0;
}

void check_temperature(float temp) {
    if (temp > 35.0) {
        printf("😱 Whoa! It's getting hot in here! (%.1f°C)\n", temp);
    } else if (temp < 20.0) {
        printf("🥶 Brrrr! I think I saw penguins outside! (%.1f°C)\n", temp);
    } else {
        printf("😊 Everything's just peachy! (%.1f°C)\n", temp);
    }
}

void random_temperature_noise() {
    char *noises[] = {
        "    - Aah, the sweet sound of the heater on! 🔥",
        "    - Is it a sauna in here or is it just me? ☀️",
        "    - I could use a fan... or a snow maker! 🧊",
        "    - Ah, nothing like the smell of burnt toast and high temperatures! 🍞",
        "    - May I suggest ice cream to cool things down? 🍦",
        "    - Heat wave alert! Hide your ice cubes! 🧊🛑"
    };
    
    int random_index = rand() % (sizeof(noises) / sizeof(noises[0]));
    printf("%s\n", noises[random_index]);
}

int main() {
    srand(time(0)); // Seeding random number generator
    float current_temperature;

    display_welcome_message();

    while (1) {
        current_temperature = generate_random_temperature();
        printf("Current Temperature: %.1f°C\n", current_temperature);
        check_temperature(current_temperature);
        random_temperature_noise();

        printf("Sleeping for a while... Zzz... 💤\n");
        sleep(3); // The program uses sleep to simulate the passage of time
        
        // Crank it up with a swipe of humor!
        printf("Did you know? Young trees are pretty shady! 😆\n");
    }

    return 0; // This would never actually run, but here for good manners!
}