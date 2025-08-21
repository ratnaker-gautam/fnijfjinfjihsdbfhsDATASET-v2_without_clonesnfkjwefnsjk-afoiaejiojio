//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void haunt_house(void)
{
    // Open the front door
    system("open -a front_door.wav");

    // Turn on the lights
    system("start lights.bat");

    // Create a random spooky sound
    int sound_num = rand() % 5;
    switch (sound_num)
    {
        case 0:
            system("play creepy_laughter.wav");
            break;
        case 1:
            system("play moaning_sound.wav");
            break;
        case 2:
            system("play ghostly_whispers.wav");
            break;
        case 3:
            system("play eerie_music.wav");
            break;
        case 4:
            system("play shattering_glass.wav");
            break;
    }

    // Move the ghostly figure
    system("start ghostly_figure.bat");

    // Fade out the lights
    system("stop lights.bat");

    // Close the front door
    system("close -a front_door.wav");

    // Wait a while
    sleep(rand() % 5);

    // Repeat the haunting process
    haunt_house();
}

int main()
{
    // Start the haunting process
    haunt_house();

    return 0;
}