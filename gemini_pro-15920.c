//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Romeo and Juliet smart home light control program

// Characters
struct {
    char *name;
    int light;
} romeo, juliet;

// Functions
void say(char *name, char *message) {
    printf("%s: %s\n", name, message);
}

void turn_on_light(struct {
    char *name;
    int light;
} *person) {
    person->light = 1;
    say(person->name, "I turn on the light.");
}

void turn_off_light(struct {
    char *name;
    int light;
} *person) {
    person->light = 0;
    say(person->name, "I turn off the light.");
}

int main() {
    // Initialize characters
    romeo.name = "Romeo";
    romeo.light = 0;
    juliet.name = "Juliet";
    juliet.light = 0;

    // Scene 1
    say("Narrator", "Romeo and Juliet are in their homes.");
    say(romeo.name, "Wherefore art thou, Juliet?");
    say(juliet.name, "O Romeo, Romeo! Wherefore art thou Romeo?");

    // Scene 2
    say("Narrator", "Romeo goes to Juliet's house.");
    turn_on_light(&romeo);
    say(romeo.name, "I see a light in Juliet's window.");
    turn_on_light(&juliet);
    say(juliet.name, "I see Romeo in the garden.");

    // Scene 3
    say("Narrator", "Romeo and Juliet meet in the garden.");
    say(romeo.name, "My bounty is as boundless as the sea,");
    say(juliet.name, "My love as deep; the more I give to thee,");
    say(romeo.name, "The more I have, for both are infinite.");

    // Scene 4
    say("Narrator", "Romeo and Juliet kiss.");
    turn_off_light(&romeo);
    turn_off_light(&juliet);
    say("Narrator", "They go their separate ways.");

    return 0;
}