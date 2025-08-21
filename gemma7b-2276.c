//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: recursive
#include <stdio.h>
#include <math.h>

void solar_system(int planet_no)
{
    switch (planet_no)
    {
        case 1:
            // Sun
            printf("Planet No: %d, Name: Sun, Distance: 0, Speed: 0\n", planet_no);
            break;
        case 2:
            // Mercury
            printf("Planet No: %d, Name: Mercury, Distance: 59, Speed: 48\n", planet_no);
            break;
        case 3:
            // Venus
            printf("Planet No: %d, Name: Venus, Distance: 67, Speed: 24\n", planet_no);
            break;
        case 4:
            // Earth
            printf("Planet No: %d, Name: Earth, Distance: 93, Speed: 29.7\n", planet_no);
            break;
        case 5:
            // Mars
            printf("Planet No: %d, Name: Mars, Distance: 248, Speed: 24\n", planet_no);
            break;
        case 6:
            // Jupiter
            printf("Planet No: %d, Name: Jupiter, Distance: 520, Speed: 13.8\n", planet_no);
            break;
        case 7:
            // Saturn
            printf("Planet No: %d, Name: Saturn, Distance: 886, Speed: 9.6\n", planet_no);
            break;
        case 8:
            // Uranus
            printf("Planet No: %d, Name: Uranus, Distance: 1,780, Speed: 6.8\n", planet_no);
            break;
        case 9:
            // Neptune
            printf("Planet No: %d, Name: Neptune, Distance: 2,280, Speed: 6.2\n", planet_no);
            break;
        case 10:
            // Pluto
            printf("Planet No: %d, Name: Pluto, Distance: 2,480, Speed: 2.2\n", planet_no);
            break;
    }

    if (planet_no < 10)
    {
        solar_system(planet_no + 1);
    }
}

int main()
{
    solar_system(1);

    return 0;
}