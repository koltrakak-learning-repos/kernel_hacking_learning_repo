#include <sys/syscall.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

int main() {
  if (syscall(473))
    perror("Sorry, call failed");
  else
    printf("Congratulations, call succeeded!\n");
  return 0;
}