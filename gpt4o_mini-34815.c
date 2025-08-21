//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 10
#define MAX_LINE_LENGTH 200

typedef struct {
    char *subject;
    char *theory;
} Conspiracy;

void initialize_conspiracies(Conspiracy *conspiracies) {
    conspiracies[0].subject = "The Moon Landing";
    conspiracies[0].theory = "was staged in a Hollywood basement by NASA and Stanley Kubrick.";

    conspiracies[1].subject = "Birds";
    conspiracies[1].theory = "are actually surveillance drones created by the government to monitor us.";

    conspiracies[2].subject = "Vaccines";
    conspiracies[2].theory = "contain microchips that allow the government to track our every move.";

    conspiracies[3].subject = "Celebrities";
    conspiracies[3].theory = "are all part of a secret society that sacrifices their own for fame.";

    conspiracies[4].subject = "Area 51";
    conspiracies[4].theory = "is a front for a base where extraterrestrial life is studied and weaponized.";

    conspiracies[5].subject = "The Internet";
    conspiracies[5].theory = "was developed by the CIA to monitor communications and control the global narrative.";

    conspiracies[6].subject = "The Earth";
    conspiracies[6].theory = "is actually flat and NASA has been hiding the truth to maintain power.";

    conspiracies[7].subject = "Time Travel";
    conspiracies[7].theory = "exists and has been used by major corporations to alter historical events for profit.";

    conspiracies[8].subject = "Reptilian Elite";
    conspiracies[8].theory = "humans are controlled by shape-shifting reptilian aliens disguised as high-ranking officials.";

    conspiracies[9].subject = "Financial Collapse";
    conspiracies[9].theory = "is a planned event orchestrated by the elite to create a new world order.";
}

void generate_random_conspiracy(Conspiracy *conspiracies, int size) {
    srand(time(NULL));
    int index = rand() % size; // Generate a random index

    printf("Did you know? %s %s\n", conspiracies[index].subject, conspiracies[index].theory);
}

int main() {
    Conspiracy conspiracies[MAX_CONSPIRACIES];
    initialize_conspiracies(conspiracies);

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a conspiracy theory...\n");
    
    while (1) {
        getchar(); // Wait for user to press Enter
        generate_random_conspiracy(conspiracies, MAX_CONSPIRACIES);
        printf("Want to hear another theory? Press Enter to continue or type 'exit' to quit.\n");
        
        char input[MAX_LINE_LENGTH];
        fgets(input, MAX_LINE_LENGTH, stdin);

        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
    }

    printf("Thanks for using the Random Conspiracy Theory Generator! Stay curious!\n");
    return 0;
}