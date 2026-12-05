#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#define RED   "\033[31m"
#define BRIGHT_RED "\033[91m"
#define GREEN "\033[32m]"
#define ORANGE "\033[38;5;214m"
#define RESET "\033[0m"
#include "my_mastermind.h"

int main(int argc, char *argv[]){
  char *codedemymastermind = NULL; // the secret code (NULL = not chosen yet)
  int attemps = 10;
  char buffer[6]; // 4 digits + '\n' + '\0'
  int flag = 0; // 1 if we malloc the code ourselves (so we have to free it)
  int ended = 0; // 1 if stdin closed while we were reading

  // go through the arguments to find -c and -t
  for (int i = 1; i < argc; i++) {
    if(argv[i][0] != '-'){
        continue;
    }
      if (strcmp(argv[i], "-c") == 0){ // strcmp = compare to character chains
          // the code must be right after -c and valid
          if (i + 1 < argc && is_valid_code(argv[i + 1])){
              codedemymastermind = argv[i + 1];
            } else {
                printf(RED "Wrong code, expected code of 4 numbers between 0 and 8 included\n" RESET);
                return -1;
            }
        } 
          else if (strcmp(argv[i], "-t") == 0){ // strcmp = compare to character chains
            if (i + 1 < argc){
                attemps = atoi(argv[i + 1]); // convert the string to an int
                // can't have 0 or negative attempts
                if (attemps <= 0){
                    printf(RED "Wrong amount of attemps, the number of attemps should be a positive number above 0\n" RESET);
                    return -1;
                }
            }
        } 
          else {
            // unknown option
            printf(RED "Invalid parametre: %s\nTry with a -c or -t\n" RESET , argv[i]);
            return -1;
        }
    }
    
    printf("Will you find the secret code?\n");
    printf("Please enter a valid guess\n");

  // no -c given so we make a random code
  if (codedemymastermind == NULL){
    codedemymastermind = generate_code();
    if (codedemymastermind == NULL){
      return 1; // malloc failed
    }
    flag = 1; // remember to free it at the end
  }

  // one loop turn = one round
  for (int j = 0; j < attemps; j++){
    printf("---\n");
    printf("Round %d\n", j);
    int n = 0; // number of bytes read

    // ask again until the guess is valid
    while (1){
      printf(">");
      fflush(stdout); //empty cache of printf
      n = read(0, buffer, 5); //reads file 0 and returns 5 bytes
        int had_newline = 0;
        if (n > 0){
            int had_newline = (buffer[n - 1] == '\n'); // check if the last char is the enter
      
            if (had_newline){
                n--; // remove the '\n' from the length
            }            
        }
        else{
            // nothing to read anymore (ctrl+D)
            free(codedemymastermind);
            return 0; 
        }

      buffer[n] = '\0'; // make it a real string

      if (is_valid_code(buffer) == 1){
        break; // good guess, leave the loop
      }

      printf(RED "Wrong input!\n" RESET);

      // if the line was longer than 5 chars, we throw away what is left
      if (!had_newline){
        char c;
        int r = read(0, &c, 1);
        while (r > 0 && c != '\n'){
          r = read(0, &c, 1);
        }
        if (r <= 0){
          ended = 1; // stdin closed
          break;
        }
      }
    }
    
    // stdin closed so we stop the game
    if (ended == 1){
      break;
    }
    
    struct t_result r = placements(buffer, codedemymastermind); // compare the guess with the code
    
    if (r.well_placed_pieces == 4){ //all pieces are placed correctly
      printf(GREEN "Congratz! You did it!\n" RESET);
      break;
    }

    else{
      printf(GREEN "Well placed pieces: %d\n" RESET, r.well_placed_pieces);
      printf(ORANGE "Misplaced pieces: %d\n" RESET, r.misplaced_pieces);
        if (j == attemps - 1){ // last attempt used and not found
          printf(RED "GAME OVER\n" RESET);
          printf(BRIGHT_RED "The code was: %s\n" RESET, codedemymastermind);
        }
    }
  }
  // free only if the code was malloc by generate_code
  if (flag != 0){
    free(codedemymastermind);
  }

  return 0;
}