//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: surrealist
#include <stdio.h>
#include <math.h>

void dreamSequence(double principal, double interest_rate, int years, double *final_mortgage) {
    // Floating in a sea of numbers, the principal becomes a boat
    // and the interest rate, a whisper from the depth.
    double monthly_rate = interest_rate / 12 / 100;
    int total_payments = years * 12;
    
    // The code dances through time, calculating the ethereal payment,
    // connecting threads of mortgages, like dots in a cosmic constellation
    *final_mortgage = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -total_payments));
}

void surrealDocumentation() {
    // An ode to what we seek: a contract signed in dreamscape ink
    printf("------------------------------------------------------\n");
    printf("               MORTGAGE CALCULATOR                    \n");
    printf("------------------------------------------------------\n");
    printf("This calculator transforms the mundane into the magical.\n");
    printf("Behold the blending of dream and number, a tapestry of the possible.\n");
    printf("------------------------------------------------------\n");
}

void gatherInputs(double *principal, double *interest_rate, int *years) {
    // A portal opens, whisking you into the world of calculations.
    printf("Enter the principal amount (like the first step on a rainbow): ");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (imagine the wind's gentle breath): ");
    scanf("%lf", interest_rate);
    
    printf("Enter the number of years (time is a rubber band, stretching in your mind): ");
    scanf("%d", years);
}

void displayOutput(double final_mortgage, int years) {
    // As if pulling back a curtain, revealing the hidden truth of the dream
    printf("------------------------------------------------------\n");
    printf("Your monthly mortgage payment will be: $%.2f\n", final_mortgage);
    printf("In a span of %d years, dreams will take flight on the wings of finance.\n", years);
    printf("------------------------------------------------------\n");
}

int main() {
    // The beginning of a journey through the fog of numbers
    double principal, interest_rate, final_mortgage;
    int years;
    
    // A dance of functions, each weaving a part of the story
    surrealDocumentation();
    gatherInputs(&principal, &interest_rate, &years);
    dreamSequence(principal, interest_rate, years, &final_mortgage);
    displayOutput(final_mortgage, years);

    // The echoes of our calculations fade away into the distance
    printf("And as the figures dissolve into the ether, remember this moment.\n");
    return 0;
}