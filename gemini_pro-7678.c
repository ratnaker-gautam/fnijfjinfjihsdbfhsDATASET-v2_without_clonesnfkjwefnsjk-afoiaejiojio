//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: funny
// Welcome to the world's most entertaining mortgage calculator!

#include <stdio.h>
#include <math.h>

int main() {
    // Let's get to know you, mortgage seeker!
    char *name;
    printf("What's your name, my aspiring homeowner?\n");
    scanf("%s", name);
    printf("Greetings, %s! Let's calculate your mortgage like a bunch of financial wizards.\n", name);

    // Time for some number magic!
    double loan_amount;
    printf("How much do you want to borrow, my monetary maestro?\n");
    scanf("%lf", &loan_amount);
    printf("Ooh, a loan of %.2lf. That's a nice chunk of change!\n", loan_amount);

    double interest_rate;
    printf("What's the interest rate on this loan, my mathematical marvel?\n");
    scanf("%lf", &interest_rate);
    printf("An interest rate of %.2lf. May your payments be as low as limbo!\n", interest_rate);

    int loan_term;
    printf("How many years will you be paying off this mortgage, my temporal tycoon?\n");
    scanf("%d", &loan_term);
    printf("%d years. May your mortgage term be shorter than a leprechaun's hat!\n", loan_term);

    // Let's do some fancy math to get your monthly payment.
    double monthly_payment;
    monthly_payment = (interest_rate / 12) * loan_amount / (1 - pow(1 + interest_rate / 12, -loan_term * 12));

    // Now, let's print out the magical result!
    printf("Drumroll, please! Your monthly mortgage payment is... %.2lf!\n", monthly_payment);
    printf("Congratulations, %s! You're one step closer to owning your dream home.\n", name);

    // But wait, there's more! Let's add a touch of humor to your mortgage journey.

    // Let's see if you're a mortgage master or a mortgage misfit...
    if (monthly_payment < 1000) {
        printf("Wow, %s, you're a mortgage maestro! You'll be paying off that loan like a ninja turtle on a skateboard!\n", name);
    } else if (monthly_payment < 2000) {
        printf("Not bad, %s. You're on the right track to becoming a mortgage mogul. Just keep chipping away at that loan like a beaver with a sweet tooth!\n", name);
    } else if (monthly_payment < 3000) {
        printf("Hmm, %s, you're like a mortgage marathon runner. Just keep chugging along and you'll eventually cross the finish line!\n", name);
    } else if (monthly_payment < 4000) {
        printf("Oh dear, %s, you're in the mortgage danger zone. But hey, even superheroes need a mortgage sometimes!\n", name);
    } else {
        printf("Yikes, %s, you're facing a mortgage Mount Everest! But don't worry, you've got the determination of a mountain goat. You'll conquer it one payment at a time!\n", name);
    }

    // Ending with a touch of financial wisdom.
    printf("Remember, %s, a mortgage is like a rollercoaster. There will be ups and downs, but as long as you stay on track, you'll reach your financial destination in style!\n", name);

    return 0;
}