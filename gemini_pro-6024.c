//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: irregular
//Ahoy there, matey! Let's embark on an encryption adventure with a touch of swashbuckling flair. Brace yerselves for a code that's as enigmatic as the siren's song.

#include <stdio.h>
#include <stdlib.h>

int main() {
  //Shiver me timbers! Let's set up our encryption key, a secret that holds the power to scramble and unscramble our message.
  int key = 10;

  //Prepare the message to be encrypted. Let's make it a treasure map for our loot-hungry souls.
  char message[] = "X marks the spot, me hearties!";

  //Now, let's walk the plank with our encryption algorithm, a masterful blend of arithmetic and bitwise trickery.
  int enc_i, enc_char;
  for (enc_i = 0; enc_i < strlen(message); enc_i++) {
    //Grab a character from the message and store it in the hold.
    char char_i = message[enc_i];

    //Time for some encryption sorcery! Let's shift each character by our secret key.
    enc_char = char_i + key;

    //To ensure we don't go overboard, let's keep our characters within the realm of printable ASCII.
    enc_char = (enc_char % 126) + 33;

    //Stow away the encrypted character back into the message.
    message[enc_i] = enc_char;
  }

  //Our encrypted message is ready, me matey! Let's hoist it high and share it with our fellow pirates.
  printf("Take heed, me hearties! The encrypted message be: %s\n", message);

  //Now, for the grand finale, let's unscramble the message using the same key that locked it away.
  int dec_i, dec_char;
  for (dec_i = 0; dec_i < strlen(message); dec_i++) {
    //Retrieve the encrypted character from the message.
    char dec_char = message[dec_i];

    //Time to undo the encryption spell by reversing the key's effect.
    dec_char -= key;

    //Once again, let's make sure we stay within the boundaries of printable ASCII.
    dec_char = (dec_char % 126) + 33;

    //Replace the encrypted character with its decrypted counterpart.
    message[dec_i] = dec_char;
  }

  //Finally, the treasure map is revealed! Let's set sail and claim our riches.
  printf("Avast there! The decrypted message be: %s\n", message);

  return 0;
}