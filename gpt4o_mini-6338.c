//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

const char *fortunes[MAX_FORTUNES] = {
    "A new opportunity will come knocking soon.",
    "Beware of unexpected travel arrangements.",
    "You will find joy in the most mundane tasks.",
    "A secret admirer will reveal themselves shortly.",
    "Good fortune is in your near future.",
    "An old friend will reconnect with you.",
    "Expect a pleasant surprise this week.",
    "You have the power to change your destiny.",
    "Be cautious; someone close is not to be trusted.",
    "A new hobby will bring creative fulfillment."
};

void print_greeting() {
    printf("*********************************\n");
    printf("* Welcome to the Curious Fortune Teller *\n");
    printf("*********************************\n");
}

void print_fortunes() {
    printf("Here are the available fortunes:\n");
    for (int i = 0; i < MAX_FORTUNES; i++) {
        printf("%d: %s\n", i + 1, fortunes[i]);
    }
}

int get_random_fortune() {
    return rand() % MAX_FORTUNES;
}

void tell_fortune() {
    printf("Shuffling the cards...\n");
    sleep(1);
    int index = get_random_fortune();
    printf("Your fortune is: %s\n", fortunes[index]);
}

void read_user_birthdate() {
    int day, month, year;
    char sign[20];

    printf("Please enter your birth date (DD MM YYYY): ");
    scanf("%d %d %d", &day, &month, &year);

    if (month == 1) {
        if (day <= 19) strcpy(sign, "Capricorn");
        else strcpy(sign, "Aquarius");
    } else if (month == 2) {
        if (day <= 18) strcpy(sign, "Aquarius");
        else strcpy(sign, "Pisces");
    } else if (month == 3) {
        if (day <= 20) strcpy(sign, "Pisces");
        else strcpy(sign, "Aries");
    } else if (month == 4) {
        if (day <= 19) strcpy(sign, "Aries");
        else strcpy(sign, "Taurus");
    } else if (month == 5) {
        if (day <= 20) strcpy(sign, "Taurus");
        else strcpy(sign, "Gemini");
    } else if (month == 6) {
        if (day <= 20) strcpy(sign, "Gemini");
        else strcpy(sign, "Cancer");
    } else if (month == 7) {
        if (day <= 22) strcpy(sign, "Cancer");
        else strcpy(sign, "Leo");
    } else if (month == 8) {
        if (day <= 22) strcpy(sign, "Leo");
        else strcpy(sign, "Virgo");
    } else if (month == 9) {
        if (day <= 22) strcpy(sign, "Virgo");
        else strcpy(sign, "Libra");
    } else if (month == 10) {
        if (day <= 22) strcpy(sign, "Libra");
        else strcpy(sign, "Scorpio");
    } else if (month == 11) {
        if (day <= 21) strcpy(sign, "Scorpio");
        else strcpy(sign, "Sagittarius");
    } else {
        if (day <= 21) strcpy(sign, "Sagittarius");
        else strcpy(sign, "Capricorn");
    }

    printf("Based on your birth date, your zodiac sign is: %s\n", sign);
}

int main() {
    srand(time(NULL));
    print_greeting();
    print_fortunes();

    int choice;
    do {
        printf("Would you like to know your fortune? (1 for Yes, 0 for No): ");
        scanf("%d", &choice);
        if (choice == 1) {
            read_user_birthdate();
            tell_fortune();
        }
    } while (choice != 0);

    printf("Thank you for visiting the Curious Fortune Teller. Goodbye!\n");
    return 0;
}