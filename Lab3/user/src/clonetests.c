#include "types.h"
#include "stat.h"
#include "user.h"
#include "fs.h"
#include "threads.h"

int x = 0;

int main(int argc, char *argv[]) {
  int y = 1000;
  char *stack = malloc(4096);
  int rc = clone(stack, 4096);
  if (rc < 0) {
    exit();
  }
  if (rc == 0) {
    x++;
    y *= 2;
    printf(1, "in child x = %d, y = %d\n", x, y);
    exit();
  } else {
    waitpid(rc);
    printf(1, "in parent x = %d, y = %d\n", x, y);
  }
  exit();
}
