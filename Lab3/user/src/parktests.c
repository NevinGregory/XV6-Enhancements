#include "types.h"
#include "stat.h"
#include "user.h"
#include "fs.h"
#include "threads.h"

struct mutex lock = { 0 };

int main() {
  mutex_init(&lock);

  // Wait for threads to finish
  // setpark(lock.chan);
  park(lock.chan);
  unpark(lock.chan);

  printf(1, "Test completed.\n");
}
