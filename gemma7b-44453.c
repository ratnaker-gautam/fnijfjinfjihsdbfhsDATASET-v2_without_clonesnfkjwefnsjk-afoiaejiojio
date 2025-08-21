//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    // The Great Detective's Mind
    int deductions = 0;
    char mystery_solved = 'N';

    // The Suspect's Location
    double x_suspect = 0.0;
    double y_suspect = 0.0;

    // The Bullet's Path
    double x_bullet = 0.0;
    double y_bullet = 0.0;

    // The Detective's Tools
    double angle_of_impact = 0.0;
    double distance_to_suspect = 0.0;

    // The Mystery Begins
    printf("Welcome, dear reader, to the case of the Missing Diamond.\n");

    // Gather the evidence
    printf("Please provide the coordinates of the suspect's location: ");
    scanf("%lf %lf", &x_suspect, &y_suspect);

    printf("Now, tell me the coordinates of the bullet's trajectory: ");
    scanf("%lf %lf", &x_bullet, &y_bullet);

    // Calculate the angle of impact
    angle_of_impact = atan((y_bullet - y_suspect) / (x_bullet - x_suspect)) * 180.0 / M_PI;

    // Calculate the distance to the suspect
    distance_to_suspect = sqrt(x_bullet - x_suspect) * sqrt(y_bullet - y_suspect);

    // Draw the scene
    printf("The scene unfolds before your eyes:\n");
    printf("The suspect is located at (%lf, %lf). The bullet traveled from (%lf, %lf) at an angle of %lf degrees.\n", x_suspect, y_suspect, x_bullet, y_bullet, angle_of_impact);

    // The Deductions Begin
    deductions++;
    if (angle_of_impact == 90.0) {
        printf("The suspect was directly facing the shooter.\n");
    } else if (distance_to_suspect < 10.0) {
        printf("The suspect was close to the shooter.\n");
    } else {
        printf("The suspect was distant from the shooter.\n");
    }

    // The Conclusion
    if (deductions >= 3) {
        mystery_solved = 'Y';
        printf("The mystery is solved! The suspect is... \n");
    } else {
        printf("More deductions are needed...\n");
    }

    // The Final Note
    printf("Thank you for joining me on this thrilling journey, dear reader. The case of the Missing Diamond is closed.\n");

    return 0;
}