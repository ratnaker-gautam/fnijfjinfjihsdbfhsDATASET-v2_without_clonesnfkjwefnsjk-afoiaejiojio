//LLAMA2-13B DATASET v1.0 Category: Game ; Style: excited
// 🎉 It's Party Time! 🎉

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 🎊 Global Variables 🎊
int numPartyGuests = 0;
int partyFavorsGiven = 0;

// 🎈 Function to Generate Party Invitations 🎈
void sendPartyInvitations() {
  // 📨 Print Party Invitations 📨
  printf("🎉 Party Time! 🎉 Come one, come all! \n");
  printf("Bring your favorite party hat and a smile! 😄\n");
  printf("We'll have cake, balloons, and games galore! 🎂🎈🎊\n");
  printf("Don't be late, the party starts at 8pm! 🕰️\n");
  printf("RSVP by replying to this message! 📲\n");
}

// 🎁 Function to Give Party Favors 🎁
void givePartyFavors() {
  // 🎁 Print Party Favors 🎁
  printf("🎁 Time for party favors! 🎁\n");
  printf("Here's your party favor: a sparkly tiara! 💎👑\n");
  printf("Now you can dance the night away with style! 💃🕺\n");
}

// 🎉 Main Program 🎉
int main() {
  // 📝 Initialize Party Variables 📝
  numPartyGuests = 0;
  partyFavorsGiven = 0;

  // 📣 Send Party Invitations 📣
  sendPartyInvitations();

  // 👀 Ask User to RSVP 👀
  printf("Will you come to the party? (y/n): ");
  char rsvp = getchar();

  // 🎉 If User RSVPs Yes, Give Party Favors 🎉
  if (rsvp == 'y') {
    givePartyFavors();
  }

  // 🎊 Party Time! 🎊
  printf("Party time! 🎉\n");

  // 👋 Goodbye! 👋
  return 0;
}