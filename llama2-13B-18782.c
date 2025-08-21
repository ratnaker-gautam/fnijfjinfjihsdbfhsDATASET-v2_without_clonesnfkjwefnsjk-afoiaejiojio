//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OH_NO 1
#define OH_YES 2

int main() {
  int err_code = 0; // We'll keep track of errors here

  // Let's pretend we're building a rocket ship!
  printf("Building a rocket ship... \n");

  // Step 1: Gather materials
  if (fetch_materials() == OH_NO) {
    err_code = 1; // Materials not found, oh no!
    printf("Materials not found! :(");
  }

  // Step 2: Assemble the rocket
  if (assemble_rocket() == OH_NO) {
    err_code = 2; // Assembly failed, boo!
    printf("Rocket assembly failed :(");
  }

  // Step 3: Launch the rocket
  if (launch_rocket() == OH_NO) {
    err_code = 3; // Launch failed, oh no!
    printf("Rocket launch failed :(");
  }

  // Check for any errors
  if (err_code != 0) {
    printf("Rocket building failed :(");
  } else {
    printf("Rocket built successfully! Yay! \n");
  }

  return err_code;
}

// Functions to handle errors
int fetch_materials() {
  int err_code = 0;

  // Let's pretend we need to fetch some materials from the store
  if (materials_not_found()) {
    err_code = OH_NO; // Materials not found, oh no!
  }

  return err_code;
}

int assemble_rocket() {
  int err_code = 0;

  // Let's pretend we need to assemble the rocket
  if (rocket_assembly_failed()) {
    err_code = OH_NO; // Assembly failed, boo!
  }

  return err_code;
}

int launch_rocket() {
  int err_code = 0;

  // Let's pretend we need to launch the rocket
  if (rocket_launch_failed()) {
    err_code = OH_NO; // Launch failed, oh no!
  }

  return err_code;
}

int materials_not_found() {
  return OH_NO; // Materials not found, oh no!
}

int rocket_assembly_failed() {
  return OH_NO; // Assembly failed, boo!
}

int rocket_launch_failed() {
  return OH_NO; // Launch failed, oh no!
}