//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void present_intro() {
    printf("Welcome, fair traveler, to the realm of fate,\n");
    printf("Where love and destiny doth intertwine, however late.\n\n");
    printf("Step forth and let us glimpse the stars above,\n");
    printf("For thy fortune shall reveal the truths of love.\n\n");
}

char* choose_fortune() {
    char* fortunes[] = {
        "In fair Verona, where we lay our scene,\n"
        "A love so bright shall make the dark seem lean.\n"
        "Seek thine heart for passion, true and bold,\n"
        "For love, once lost, is a tale to be told.\n",

        "The stars declare a union to unfold,\n"
        "Two souls entwined by love's sweet hold.\n"
        "But beware, dear heart, of jealousy’s call,\n"
        "For love can rise, but also dare to fall.\n",

        "When the moon sails high and the night is deep,\n"
        "Whispers of thy beloved shall prompt sweet sleep.\n"
        "Take heed of dreams that softly kiss thy brow,\n"
        "For they may show thee the path to love's vow.\n",

        "Though fate may twist like a tempestuous sea,\n"
        "True love can conquer and set thee free.\n"
        "But lo, do not haste where troubles weave,\n"
        "For patience is a virtue thine heart must believe.\n",

        "The lark sings sweet above the rose's bloom,\n"
        "Let not despair in love lead to doom.\n"
        "Find joy in thy journey, let laughter abound,\n"
        "For in friendship's embrace, true love may be found.\n"
    };
    int num_fortunes = sizeof(fortunes) / sizeof(fortunes[0]);
    return fortunes[rand() % num_fortunes];
}

void ask_for_name() {
    char name[50];
    printf("Pray tell, what name dost thou carry in thy heart? ");
    fgets(name, sizeof(name), stdin);
    printf("\nAh, noble %s, the stars await thy question.\n\n", name);
}

void let_us_divine() {
    printf("What dost thou seek? A glimpse of love's direction,\n");
    printf("Or perhaps the truth of fate's affection?\n");
    printf("Fear not, dear heart, for I shall unveil,\n");
    printf("A fortune bright, 'neath love's sweet veil.\n");
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    
    present_intro();  // Introduction to the fortune teller
    ask_for_name();   // Asking for the user's name
    let_us_divine();  // Inviting the user to ask a question

    char* fortune = choose_fortune();  // Get a fortune
    printf("Herein lies thy fortune:\n\n");
    printf("%s\n", fortune);  // Print the chosen fortune

    printf("Thus concludes our journey through fate and love,\n");
    printf("May the stars shine bright, and blessings flow from above.\n");
    return 0;
}