//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>

typedef struct {
    char name[20];
    double x, y;
} Character;

double distance(Character a, Character b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void loveEquation(Character a, Character b) {
    double totalLove = a.x + a.y + b.x + b.y;
    printf("Ah, love! The sum of %s's and %s's heart coordinates is: %.2f\n", a.name, b.name, totalLove);
}

void heartCoordinates(Character *character) {
    printf("Enter coordinates for %s (x, y):\n", character->name);
    scanf("%lf %lf", &character->x, &character->y);
}

int main() {
    Character romeo, juliet;

    // Setting the names of our star-crossed lovers
    snprintf(romeo.name, sizeof(romeo.name), "Romeo");
    snprintf(juliet.name, sizeof(juliet.name), "Juliet");

    // Gaining the coordinates of their hearts
    heartCoordinates(&romeo);
    heartCoordinates(&juliet);

    // Calculating the distance between Romeo and Juliet
    double dist = distance(romeo, juliet);
    printf("Ah, the distance between %s and %s's hearts is: %.2f\n", romeo.name, juliet.name, dist);

    // Demonstrating their love equation
    loveEquation(romeo, juliet);

    // A little drama: what if they could only be together if the distance is less than a threshold?
    double threshold = 5.0;
    if (dist < threshold) {
        printf("Lo! The distance is but %.2f, close enough for true love to flourish!\n", dist);
    } else {
        printf("Alas! The distance is too great: %.2f. Love cannot be.\n", dist);
    }

    // Jesper's wise words about love.
    printf("As the wise Jesper once said, 'Distance may separate us, but it will never diminish our love.'\n");

    // Ask for a romantic gesture calculation of their powers
    printf("Let us calculate the romantic power (as the product of their coordinates).\n");
    double romanticPower = (romeo.x * romeo.y) + (juliet.x * juliet.y);
    printf("The romantic power of %s and %s's coordinates is: %.2f\n", romeo.name, juliet.name, romanticPower);

    // The endearing conclusion
    printf("A tale of two lovers whose coordinates unite them...\n");
    printf("Love is not just a feeling; it is also a calculation: %.2f!\n", romanticPower + dist);

    return 0;
}