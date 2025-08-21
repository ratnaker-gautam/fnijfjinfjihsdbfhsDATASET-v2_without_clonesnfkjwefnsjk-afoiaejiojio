//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 500
#define MAX_OPTION 5

const char *subjects[] = {
    "aliens", "the government", "the media", "technology companies", "big pharma",
    "the Illuminati", "global warming hoaxers", "secret societies", "the internet", "social media"
};

const char *actions[] = {
    "monitoring", "controlling", "manipulating", "brainwashing", "distracting",
    "hiding", "silencing", "infiltrating", "diverting your attention from", "suppressing"
};

const char *outcomes[] = {
    "to rule the world.", "to create a new world order.", "to distract us from the truth.",
    "to keep us in ignorance.", "to manipulate our perceptions.",
    "to cover up their own failures.", "to bend reality to their will.",
    "to promote their own agendas.", "to steal our freedoms.", "to shape our minds."
};

const char *connections[] = {
    "If you look closely at the patterns, you will see that they share a common origin.",
    "The facts align like clockwork, painting a clear picture.",
    "Every conspiracy is linked, and this one is no different.",
    "Dig deep enough, and the threads of deception become transparent.",
    "The truth is hidden under layers of lies, all entangled together."
};

const char *locations[] = {
    "in underground bases", "in your neighborhood", "on social media platforms", 
    "in corporate boardrooms", "within secret government agencies",
    "in the shadows of the internet", "in the hidden corners of our cities", 
    "wherever they least expect you to look", "underneath the guise of apparent safety",
    "at the heart of our complex society"
};

void generate_conspiracy_theory() {
    int subject_index = rand() % (sizeof(subjects) / sizeof(subjects[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int outcome_index = rand() % (sizeof(outcomes) / sizeof(outcomes[0]));
    int connection_index = rand() % (sizeof(connections) / sizeof(connections[0]));
    int location_index = rand() % (sizeof(locations) / sizeof(locations[0]));

    printf("Conspiracy Theory:\n");
    printf("Beware, this is not just a figment of your imagination: %s are currently %s %s %s \n", 
           subjects[subject_index], actions[action_index], locations[location_index], connections[connection_index]);
    printf("It is all leading to the ultimate plan: %s\n", outcomes[outcome_index]);
}

int main() {
    srand(time(NULL));

    int theories_generate = 5; // You can change this to generate more theories

    for (int i = 0; i < theories_generate; i++) {
        generate_conspiracy_theory();
        printf("\n");
    }

    return 0;
}