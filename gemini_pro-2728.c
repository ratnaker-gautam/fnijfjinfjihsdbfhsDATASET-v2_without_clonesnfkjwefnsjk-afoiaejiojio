//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: Romeo and Juliet
// A tragic tale of two star-crossed lovers, forever entwined in the tapestry of time.

#include <stdio.h>

// Declare our star-crossed lovers: Romeo and Juliet
int Romeo, Juliet;

int main() {

    // Set the scene: Fair Verona, where our lovers reside
    printf("In fair Verona, where we lay our scene,\n"
           "Two households, both alike in dignity,\n"
           "In ancient grudge break to new mutiny.\n\n");

    // Enter Romeo, the Montague
    printf("From forth the fatal loins of these two foes\nA pair of star-cross'd lovers take their life;\n"
           "Whose misadventured piteous overthrows\n"
           "Doth with their death bury their parents' strife.\n\n");
    Romeo = 15; // Romeo's age

    // Now Juliet, the Capulet
    printf("The fearful passage of their death-mark'd love,\n"
           "And the continuance of their parents' rage,\n"
           "Which, but their children's end, nought could remove,\n"
           "Is now the two hours' traffic of our stage.\n\n");
    Juliet = 13; // Juliet's age

    // Their forbidden love blossoms
    printf("These violent delights have violent ends,\n"
           "And in their triumph die, like fire and powder,\n"
           "Which, as they kiss, consume: the sweetest honey\n"
           "Is loathsome in his own deliciousness.\n\n");
    int theirLove = Romeo * Juliet; // Multiply their ages to represent their love's intensity

    // But fate intervenes: Tybalt, Juliet's cousin
    printf("If you with a bullet pierce the air,\n"
           "It is a traveler of art, more swift\n"
           "Than that which you discharge from a bow.\n\n");
    int Tybalt = 22; // Tybalt's age

    // The tragic duel
    printf("Tybalt, the reason that I have to love\n"
           "thee better than myself, for I come to thee\n"
           "With chat that is not for thy ear.\n\n");
    int duelOutcome = Tybalt - Romeo; // Subtract Romeo's age from Tybalt's to determine the duel's outcome

    // Romeo's banishment
    printf("On pain of death, go not from hence:\n"
           "There is no Verona, no Juliet.\n"
           "And kiss, and speak, and all is peace.\n\n");
    int banishmentPenalty = duelOutcome + 3; // Add 3 years to the duel's outcome for Romeo's banishment penalty

    // Juliet's despair
    printf("Heaven is here,\n"
           "Where Juliet lives, and every cat and dog\n"
           "And little mouse, every unworthy thing,\n"
           "Live here in heaven and may look on her.\n\n");
    int JulietDespair = Juliet - banishmentPenalty; // Subtract banishment penalty from Juliet's age to represent her despair

    // The Friar's plan
    printf("Hold thy desperate hand:\n"
           "Art thou a man? Thy form cries out thou art:\n"
           "Thy tears are womanish; thy wild acts denote\n"
           "Th' unreasonable fury of a beast.\n\n");
    int friarPlanSuccess = JulietDespair / 2; // Divide Juliet's despair by 2 to represent the Friar's plan's success

    // The final tragedy
    printf("O, here\n"
           "Will I set up my everlasting rest,\n"
           "And shake the yoke of inauspicious stars\n"
           "From this world-wearied flesh.\n\n");
    int finalTragedy = theirLove - banishmentPenalty - JulietDespair; // Subtract banishment penalty and Juliet's despair from their love to represent the final tragedy

    // The lovers' eternal union
    printf("Thus with a kiss, I die.\n\n"
           "Where be these enemies? Capulet!\n"
           "Montague!\n"
           "See what a scourge is laid upon your hate,\n"
           "That heaven finds means to kill your joys with love.\n\n");
    int eternalUnion = Romeo + Juliet - Tybalt - finalTragedy; // Add Romeo's and Juliet's ages, subtract Tybalt's and the final tragedy to represent their eternal union

    // Their love story echoes through time
    printf("For never was a story of more woe\n"
           "Than this of Juliet and her Romeo.\n\n");
    printf("Their love and sacrifice forever endears them\n"
           "To the hearts of all who hear their tale.\n"
           "May their memory live on, forever entwined,\n"
           "In the tapestry of time, a timeless Valentine.\n");

    return 0;
}