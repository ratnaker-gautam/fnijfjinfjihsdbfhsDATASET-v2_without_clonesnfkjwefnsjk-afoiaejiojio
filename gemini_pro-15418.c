//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

// Define our love account structures
typedef struct {
    char *name;
    int balance;
} Account;

// Our sweet little bank of love
Account accounts[100];

int main(void) {
    // Let's create our first account for our beloved
    Account myLove = {"My Dearest", 1000000};
    accounts[0] = myLove;

    // Now let's make some romantic transactions
    printf("My heart flutters as I deposit all my love into your account, my dearest.\n");
    accounts[0].balance += 500000;
    printf("Your balance now stands at %d love points, my love.\n", accounts[0].balance);

    printf("Oh, my sweet, you've made me so happy! Allow me to express my gratitude with a withdrawal.\n");
    accounts[0].balance -= 250000;
    printf("Your balance is now %d love points, my cherub.\n", accounts[0].balance);

    printf("My love, you're the most important thing in my life. Let me show you just how much I care.\n");
    accounts[0].balance *= 2;
    printf("Your balance has skyrocketed to %d love points, my darling.\n", accounts[0].balance);

    // Let's create another account for our best friend
    Account bestFriend = {"My Best Friend", 500000};
    accounts[1] = bestFriend;

    // We love our best friend too, but not as much as our beloved
    printf("My dear best friend, I cherish our bond dearly.\n");
    accounts[1].balance += 250000;
    printf("Your balance now stands at %d love points, my friend.\n", accounts[1].balance);

    // Oh no, our beloved has withdrawn some love!
    printf("My heart sinks as I see your balance has decreased, my love.\n");
    accounts[0].balance -= 100000;
    printf("Your balance is now %d love points, my darling.\n", accounts[0].balance);

    // We must make it up to our beloved
    printf("My love, I'm so sorry. Let me make it up to you.\n");
    accounts[0].balance += 300000;
    printf("Your balance has been restored to %d love points, my cherished one.\n", accounts[0].balance);

    // We can't forget our best friend either
    printf("My dear best friend, I value our friendship more than words can say.\n");
    accounts[1].balance += 100000;
    printf("Your balance now stands at %d love points, my friend.\n", accounts[1].balance);

    // Let's check our total love bank balance
    int totalBalance = 0;
    for (int i = 0; i < 100; i++) {
        totalBalance += accounts[i].balance;
    }

    printf("Our love bank balance is now %d love points.\n", totalBalance);

    printf("My love, my best friend, and all the people I hold dear, know that my love for you is boundless and eternal.\n");

    return 0;
}