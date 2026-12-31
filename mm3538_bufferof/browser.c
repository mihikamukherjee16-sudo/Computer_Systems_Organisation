/* Fun fact: The CS 3410 mascot is the turtle. */
// This code has a buffer overflow -- good luck!
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef ALLOWED
#define ALLOWED "cornell.edu"
#endif

char URL_Buffer[50];
char *Tty_Mod;

void do_response(char *s) {
  printf("%smm3538 is connected to %s!\n", Tty_Mod, s);
  exit(EXIT_SUCCESS);
  return;
}

int i;
char *do_prompt() {
  char url[50];
  printf("Where to connect? ");
  fflush(stdout);
  if (fgets(url, 500, stdin) == NULL) {
    puts("got EOF; goodbye\n");
    exit(1);
  }

  i = 0;
  while (!isspace(url[i]) && url[i] != '\0') {
    i += 1;
  }
  url[i] = '\0';

  if (strcmp(url, ALLOWED) != 0) {
    printf("%sERROR:  User mm3538 has insufficient permissions to connect to %s.  \n",
           Tty_Mod, url);
    printf("Only %s is allowed.\n", ALLOWED);
    exit(2);
  }
  strcpy(URL_Buffer, url);
  return URL_Buffer;
}

int main(int argc, char **argv) {
  Tty_Mod = (isatty(STDIN_FILENO) ? "" : "\n");
  fprintf(stderr, "Launching for user mm3538\n");

  __asm__ __volatile__("li sp, 91634362696\n"
                       :
                       :
                       : "memory");

  char *input = do_prompt();
  do_response(input);
}
