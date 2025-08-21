//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100

void display_intro() {
    printf("=========================================\n");
    printf("    Welcome to the Introspective Quest  \n");
    printf("=========================================\n");
    printf("In this adventure, you will navigate through\n");
    printf("your own thoughts, seek the truth, and make\n");
    printf("decisions that will change your journey.  \n");
    printf("What are you ready to discover about yourself?\n");
    printf("=========================================\n");
}

void prompt_user(char *input) {
    printf("> ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove trailing newline
}

void first_choice() {
    printf("You find yourself in a dark room. There are two doors in front of you:\n");
    printf("1. The door to your left, labeled 'Fear'.\n");
    printf("2. The door to your right, labeled 'Hope'.\n");
    printf("Which door do you choose? (left/right)\n");

    char choice[MAX_INPUT_LENGTH];
    prompt_user(choice);

    if (strcmp(choice, "left") == 0) {
        printf("You step through the door labeled 'Fear'.\n");
        printf("The darkness deepens, and you are faced with a mirror reflecting your doubts.\n");
    } else if (strcmp(choice, "right") == 0) {
        printf("You walk into the 'Hope' door. A warm light envelops you,\n");
        printf("and you feel a sense of calm wash over your worries.\n");
    } else {
        printf("Confused by your indecision, you stand in place, contemplating your choices.\n");
    }
}

void face_fears() {
    printf("In front of you, the mirror starts to talk.\n");
    printf("'What is it that you fear the most?'\n");
    printf("1. Fear of failure\n");
    printf("2. Fear of rejection\n");
    printf("3. Fear of the unknown\n");

    char fear_choice[MAX_INPUT_LENGTH];
    prompt_user(fear_choice);

    switch(fear_choice[0]) {
        case '1': 
            printf("You acknowledge your fear of failure. 'I am learning from my mistakes,' you say.\n");
            break;
        case '2': 
            printf("You recognize your fear of rejection. 'I must accept that not everyone will understand me,' you say.\n");
            break;
        case '3': 
            printf("You face the fear of the unknown. 'Embracing uncertainty is part of growth,' you say.\n");
            break;
        default:
            printf("The mirror shatters, leaving you with more questions than answers.\n");
            break;
    }
}

void embrace_hope() {
    printf("In the warm light, you feel a sense of ease. You hear a voice saying,\n");
    printf("'What drives you forward?'\n");
    printf("1. Passion for life\n");
    printf("2. Need to connect with others\n");
    printf("3. Desire to make a difference\n");

    char hope_choice[MAX_INPUT_LENGTH];
    prompt_user(hope_choice);

    switch(hope_choice[0]) {
        case '1': 
            printf("You express your passion for life. 'Every day is a chance to experience joy,' you proclaim.\n");
            break;
        case '2': 
            printf("You share your desire to connect with others. 'Building relationships is key to fulfillment,' you affirm.\n");
            break;
        case '3':
            printf("You voice your desire to make a difference. 'I want to leave the world better than I found it,' you assert.\n");
            break;
        default:
            printf("You wander aimlessly, unsure of what drives you.\n");
            break;
    }
}

void continue_journey() {
    printf("Are you ready to continue your journey? (yes/no)\n");
    char continue_choice[MAX_INPUT_LENGTH];
    prompt_user(continue_choice);

    if (strcmp(continue_choice, "yes") == 0) {
        printf("You decide to carry on, ready to face whatever lies ahead.\n");
    } else {
        printf("You choose to pause and reflect. It's essential to be mindful.\n");
        printf("Thank you for this brief introspection.\n");
    }
}

int main() {
    char user_input[MAX_INPUT_LENGTH];

    display_intro();
    first_choice();

    printf("Do you wish to dive deeper into your fears or embrace hope? (dive/embrace)\n");
    prompt_user(user_input);

    if (strcmp(user_input, "dive") == 0) {
        face_fears();
    } else if (strcmp(user_input, "embrace") == 0) {
        embrace_hope();
    } else {
        printf("You stand frozen between the choices, caught in your own thoughts.\n");
    }

    continue_journey();
    return 0;
}