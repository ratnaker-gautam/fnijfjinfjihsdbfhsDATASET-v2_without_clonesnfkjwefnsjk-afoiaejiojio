//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEORIES 10
#define NUM_ELEMENTS 5

const char *subjects[] = {
    "the moon landing",
    "the COVID-19 vaccine",
    "the flat Earth theory",
    "aliens controlling our government",
    "Bigfoot",
    "the disappearance of Amelia Earhart",
    "the assassination of JFK",
    "chemtrails",
    "the Illuminati",
    "false flag operations"
};

const char *verbs[] = {
    "is a cover-up for",
    "hides the truth about",
    "was orchestrated by",
    "is linked to",
    "is a distraction from",
    "is part of a larger scheme involving",
    "was created by",
    "is actually a result of",
    "disguised as",
    "reveals a secret agenda of"
};

const char *objects[] = {
    "government surveillance programs.",
    "mind control experiments.",
    "a secret society of elites.",
    "those who oppose climate change.",
    "ancient alien technology.",
    "a global economic reset plan.",
    "the media's manipulation of facts.",
    "hidden diseases in vaccines.",
    "the new world order.",
    "a conspiracy between tech companies."
};

const char *locations[] = {
    "the Bermuda Triangle.",
    "Area 51.",
    "Antarctica.",
    "the depths of the ocean.",
    "your local park.",
    "the Vatican.",
    "the Siberian wilderness.",
    "a remote island.",
    "the backroom of a corporate high-rise.",
    "a secret bunker."
};

const char *conclusions[] = {
    "This explains why nobody talks about it.",
    "But they don't want you to know this.",
    "The evidence is all around us if we look closely.",
    "It makes you question everything, doesn’t it?",
    "Isn't it strange how it all connects?",
    "Only the enlightened understand the truth.",
    "And if you connect the dots, it leads to a shocking revelation.",
    "There’s more than meets the eye.",
    "We must wake up to the deception.",
    "If you ignore it, you become part of the problem."
};

void generate_theory() {
    int subject_index = rand() % NUM_THEORIES;
    int verb_index = rand() % NUM_THEORIES;
    int object_index = rand() % NUM_THEORIES;
    int location_index = rand() % NUM_THEORIES;
    int conclusion_index = rand() % NUM_THEORIES;

    printf("Theory #1: %s %s %s In %s %s\n",
           subjects[subject_index],
           verbs[verb_index],
           objects[object_index],
           locations[location_index],
           conclusions[conclusion_index]);
}

int main() {
    srand(time(NULL));
    
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating 5 unique conspiracy theories:\n\n");
    
    for (int i = 0; i < 5; i++) {
        generate_theory();
        printf("\n");
    }

    return 0;
}