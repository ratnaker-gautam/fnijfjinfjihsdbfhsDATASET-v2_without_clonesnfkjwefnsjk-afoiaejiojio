//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our secret key, kept safe and sound in our happy little program
const char secret_key[] = "s3cr3t_k3y_w00t!";

// Function to encrypt a file
void encrypt_file(char* filename) {
  // Open the file in read mode
  FILE* input_file = fopen(filename, "r");
  if (input_file == NULL) {
    printf("Oops! Couldn't open the file for encryption. Maybe it's shy? :(\n");
    return;
  }

  // Open a new file for writing the encrypted data
  char* encrypted_filename = malloc(strlen(filename) + 5);
  strcpy(encrypted_filename, filename);
  strcat(encrypted_filename, ".enc");
  FILE* output_file = fopen(encrypted_filename, "w");
  if (output_file == NULL) {
    printf("Uh-oh! Couldn't create the encrypted file. Maybe it's out to play? :(\n");
    return;
  }

  // Read the input file character by character
  int ch;
  while ((ch = fgetc(input_file)) != EOF) {
    // Encrypt the character using our secret key
    ch ^= secret_key[ch % strlen(secret_key)];

    // Write the encrypted character to the output file
    fputc(ch, output_file);
  }

  // Close the files
  fclose(input_file);
  fclose(output_file);

  // Hooray! We've encrypted the file!
  printf("Yay! File encrypted successfully. It's like a secret treasure now! :D\n");
}

// Function to decrypt a file
void decrypt_file(char* filename) {
  // Open the encrypted file in read mode
  FILE* input_file = fopen(filename, "r");
  if (input_file == NULL) {
    printf("Aww, couldn't open the encrypted file. Maybe it's hiding in a secret lair? :(\n");
    return;
  }

  // Open a new file for writing the decrypted data
  char* decrypted_filename = malloc(strlen(filename) - 4);
  strncpy(decrypted_filename, filename, strlen(filename) - 4);
  FILE* output_file = fopen(decrypted_filename, "w");
  if (output_file == NULL) {
    printf("Oh no! Couldn't create the decrypted file. Maybe it's out on an adventure? :(\n");
    return;
  }

  // Read the encrypted file character by character
  int ch;
  while ((ch = fgetc(input_file)) != EOF) {
    // Decrypt the character using our secret key
    ch ^= secret_key[ch % strlen(secret_key)];

    // Write the decrypted character to the output file
    fputc(ch, output_file);
  }

  // Close the files
  fclose(input_file);
  fclose(output_file);

  // Ta-da! We've decrypted the file!
  printf("Woohoo! File decrypted successfully. It's like a magic trick! :D\n");
}

int main() {
  // Get the filename from the user
  char filename[100];
  printf("Hello there, happy encryptor! What file would you like to keep safe? :D\n");
  scanf("%s", filename);

  // Ask the user if they want to encrypt or decrypt
  int choice;
  printf("Ready to make some magic happen! Do you want to encrypt (1) or decrypt (2) the file? :D\n");
  scanf("%d", &choice);

  // Perform the encryption or decryption based on the user's choice
  if (choice == 1) {
    encrypt_file(filename);
  } else if (choice == 2) {
    decrypt_file(filename);
  } else {
    printf("Oops! That's not a valid choice. Try again with 1 or 2. :(\n");
  }

  return 0;
}