//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void displayHeart()
{
    printf("     .-.-.    .-.-.   \n");
    printf("   _|_._|_|__|_|_|_|_  \n");
    printf("  |                 |  \n");
    printf("   \\               /   \n");
    printf("    `-._.-._.-._.'    \n");
}

float measureTemperature()
{
    // Simulating a romantic touch with a charming temperature range
    return (float)(rand() % 301) / 10.0; // Generating a float temperature between 0.0 and 30.0
}

const char* determineMood(float temperature)
{
    if (temperature < 10.0)
        return "the chill of a winter's night yearning for warmth.";
    else if (temperature < 20.0)
        return "the gentle embrace of springtime's soft kiss.";
    else if (temperature < 25.0)
        return "the warmth of summer's fervent love.";
    else
        return "the passionate heat of a sultry romance.";
}

void romanticMessage(float temperature)
{
    printf("As I stand beneath the vast expanse of the starry night,\n");
    printf("I feel the temperature caress my skin: %.1f°C,\n", temperature);
    printf("It speaks to me with whispers of love, revealing %s\n", determineMood(temperature));
    printf("Oh, how I long for your embrace, which would warm even the coldest night.\n");
}

void hugAHeart()
{
    int count = 5;
    
    printf("Hugging the heart...\n");
    while (count > 0)
    {
        printf("Sending you a warm hug! (Count: %d)\n", count);
        count--;
        sleep(1);
    }
    printf("The warmth of love envelops us.\n");
}

void romanticWalk()
{
    srand(time(NULL)); // Seed for randomness
    printf("Shall we take a stroll, hand in hand under the moonlight?\n");

    for (int i = 0; i < 5; i++)
    {
        float temperature = measureTemperature();
        romanticMessage(temperature);
        sleep(2);
        if (i == 4)
        {
            printf("As we walk, let us make a promise: to cherish every fleeting moment together.\n");
        }
    }
}

int main()
{
    displayHeart();
    printf("Welcome, dear soul, to this romantic temperature monitor.\n");

    romanticWalk();

    hugAHeart();
    
    printf("As our journey comes to an end, I turn to you and say:\n");
    printf("Forever yours, beneath the whispering stars.\n");
    
    return 0;
}