//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Function to generate a random conspiracy topic
const char* get_random_topic() {
    const char* topics[] = {
        "the moon landing", 
        "aliens",
        "Bigfoot", 
        "the Bermuda Triangle",
        "the Flat Earth theory",
        "vaccines",
        "5G technology",
        "chemtrails",
        "secret government experiments",
        "mind control",
        "the Loch Ness Monster",
        "lizard people",
        "area 51",
        "time travelers",
        "Elvis Presley"
    };
    return topics[rand() % (sizeof(topics) / sizeof(topics[0]))];
}

// Function to generate a random element linked to the conspiracy
const char* get_random_element() {
    const char* elements[] = {
        "Illuminati", 
        "secret societies", 
        "government agendas",
        "the media", 
        "the scientific community",
        "Big Tech", 
        "the oil industry",
        "pharmaceutical companies", 
        "the Federal Reserve",
        "the educational system"
    };
    return elements[rand() % (sizeof(elements) / sizeof(elements[0]))];
}

// Function to generate a random event related to the conspiracy
const char* get_random_event() {
    const char* events[] = {
        "was staged.",
        "is underreported.",
        "is a distraction.",
        "hides the truth about our reality.",
        "has been manipulated for profit.",
        "is used for mind control.",
        "was covered up by the media.",
        "was orchestrated by the elites.",
        "leads us to believe false narratives.",
        "is directly linked to world events."
    };
    return events[rand() % (sizeof(events) / sizeof(events[0]))];
}

// Function to generate a random conspiracy theory
void generate_conspiracy_theory() {
    const char* topic = get_random_topic();
    const char* element = get_random_element();
    const char* event = get_random_event();
    
    printf("Conspiracy Theory:\n");
    printf("%s involving %s %s\n", topic, element, event);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Introduction to the program
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a conspiracy theory...\n");

    while (1) {
        // Wait for user input
        getchar();

        // Generate and display a random conspiracy theory
        generate_conspiracy_theory();

        // Prompt to generate another theory
        printf("Press Enter to generate another, or type 'exit' and press Enter to quit...\n");
        
        // Check if the user wants to exit
        char input[10];
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
    }

    // Exit message
    printf("Thank you for using the Random Conspiracy Theory Generator! Stay curious!\n");
    return 0;
}