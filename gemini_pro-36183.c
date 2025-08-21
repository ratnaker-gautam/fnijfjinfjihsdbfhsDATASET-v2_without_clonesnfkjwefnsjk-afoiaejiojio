//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

void encode(char *image, char *secret)
{
  int imageSize = strlen(image);
  int secretSize = strlen(secret);

  if (imageSize < secretSize)
  {
    printf("Error: Image is too small to hold the secret.\n");
    return;
  }

  for (int i = 0; i < secretSize; i++)
  {
    int bit = secret[i] - '0';
    int index = i * 8;

    for (int j = 0; j < 8; j++)
    {
      int mask = 1 << (7 - j);
      image[index + j] = (image[index + j] & ~mask) | ((bit & mask) << (7 - j));
    }
  }
}

void decode(char *image, char *secret)
{
  int imageSize = strlen(image);
  int secretSize = strlen(secret);

  for (int i = 0; i < secretSize; i++)
  {
    int index = i * 8;
    int bit = 0;

    for (int j = 0; j < 8; j++)
    {
      int mask = 1 << (7 - j);
      bit |= ((image[index + j] & mask) >> (7 - j));
    }

    secret[i] = bit + '0';
  }
}

int main()
{
  char image[] = "0000000000000000000000000000000000000000000000000000000000000000";
  char secret[] = "1010101010101010101010101010101010101010101010101010101010101010";

  encode(image, secret);
  printf("Encoded image: %s\n", image);

  decode(image, secret);
  printf("Decoded secret: %s\n", secret);

  return 0;
}