//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Sherlock's notebook
typedef struct {
    char *title;
    char *notes;
} Notebook;

// Watson's logbook
typedef struct {
    char *date;
    char *entry;
} Logbook;

// The case of the stolen starship
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create Sherlock's notebook
    Notebook notebook;
    notebook.title = "The Case of the Stolen Starship";
    notebook.notes = "My dear Watson, I have been called upon to investigate the mysterious theft of a starship. It seems that the ship, known as the 'Stardust,' has vanished without a trace. The captain and crew are nowhere to be found. I suspect foul play, and I believe that the key to solving this case lies in the stars themselves.";

    // Create Watson's logbook
    Logbook logbook;
    logbook.date = "Stardate 2345.08";
    logbook.entry = "We have arrived at the coordinates provided by Sherlock. The Stardust is nowhere to be seen. I am beginning to wonder if Sherlock has led us on a wild goose chase.";

    // Investigate the crime scene
    printf("Sherlock's notebook:\n%s\n\n", notebook.notes);
    printf("Watson's logbook:\n%s\n\n", logbook.entry);

    // Examine the evidence
    int num_stars = rand() % 100 + 1;
    printf("I have examined the evidence, Watson. There are %d stars in the area where the Stardust disappeared.\n", num_stars);

    // Deduce the solution
    if (num_stars < 10) {
        printf("My dear Watson, it is elementary. The Stardust must have been stolen by a group of space pirates. They would have needed to disable the ship's navigation system in order to escape undetected.");
    } else if (num_stars < 50) {
        printf("I believe that the Stardust was hijacked by a rival starship captain. He would have been able to override the ship's systems and take control of it.");
    } else {
        printf("My dear Watson, I am stumped. I cannot explain the disappearance of the Stardust.");
    }

    // Close the case
    printf("Well, Watson, it seems that we have reached the end of our investigation. The case of the stolen starship remains unsolved. But I am confident that one day, we will find the truth.");

    return 0;
}