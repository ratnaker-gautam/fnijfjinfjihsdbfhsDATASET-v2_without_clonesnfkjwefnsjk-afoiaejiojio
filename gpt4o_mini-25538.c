//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 256
#define SLEEP_TIME 1000000 // 1 second

void sleepMicroseconds(int microseconds) {
    struct timespec req = {0};
    time_t sec = (int)(microseconds / 1000000);
    microseconds -= sec * 1000000;
    req.tv_sec = sec;
    req.tv_nsec = microseconds * 1000;
    nanosleep(&req, (struct timespec *)NULL);
}

void surrealIntro() {
    printf("Welcome, traveler of the infinite plains of consciousness.\n");
    printf("Gaze into the abyss of your existence and whisper your desires.\n");
    sleepMicroseconds(SLEEP_TIME);
    printf("The winds of fate are stirring...\n");
    sleepMicroseconds(SLEEP_TIME);
}

void surrealFortunes(char fortunes[MAX_FORTUNES][BUFFER_SIZE]) {
    strcpy(fortunes[0], "A rainbow of dreams will bestow upon you a feathered serpent.");
    strcpy(fortunes[1], "Beware the cobalt stars, they whisper secrets of forgotten time.");
    strcpy(fortunes[2], "Your essence will dance with shadows under the watchful eye of a clock.");
    strcpy(fortunes[3], "A parade of jellyfish will illuminate the path to your heart's desire.");
    strcpy(fortunes[4], "Expect a flurry of cotton candy clouds to blanket your worries away.");
    strcpy(fortunes[5], "The clock ticks backwards, revealing hidden paths to the treasures of oblivion.");
    strcpy(fortunes[6], "You shall befriend a library of whispers that speaks in the tongues of dreams.");
    strcpy(fortunes[7], "Pass through the mirror, where reality bends and the surreal unfolds.");
    strcpy(fortunes[8], "An avalanche of laughter will echo in the caverns of your soul.");
    strcpy(fortunes[9], "A gentle whisper from the universe will guide you to the heart of a sunflower.");
}

void revealFortune(int index, char fortunes[MAX_FORTUNES][BUFFER_SIZE]) {
    printf("Stirring the pot of cosmic chaos...\n");
    sleepMicroseconds(SLEEP_TIME);
    printf("Your fortune is: %s\n", fortunes[index]);
}

int main() {
    char fortunes[MAX_FORTUNES][BUFFER_SIZE];
    srand(time(NULL));
    surrealFortunes(fortunes);

    surrealIntro();

    printf("Speak now, oh seeker! What is your burning question?\n");
    char question[BUFFER_SIZE];
    fgets(question, BUFFER_SIZE, stdin);
    size_t len = strlen(question);
    if (len > 0 && question[len - 1] == '\n') {
        question[len - 1] = '\0'; // Remove the newline character
    }

    printf("You asked: %s\n", question);
    printf("The cosmic forces are aligning...\n");
    sleepMicroseconds(SLEEP_TIME);
    
    int index = rand() % MAX_FORTUNES;
    revealFortune(index, fortunes);

    printf("Don’t forget, the cosmos is just a reflection of your imagination.\n");
    sleepMicroseconds(SLEEP_TIME);
    printf("Farewell, seeker of the infinite!\n");
    
    return 0;
}