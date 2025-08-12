#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched.h"  // Include sched.h to use SCHED_RR, SCHED_FIFO macros

void workfunk(int count, const char *print) {
  for (int i = 0; i < count; i++) {
    for (int j = 0; j < 1000000; j++) {
      if (j % 10000 == 0) {
        printf(1, print);
      }
    }
  }
}

int main(int argc, char *argv[]) {
  int rc = 0;
  rc = setscheduler(getpid(), SCHED_FIFO, 1);
  
  if (rc < 0) {
    printf(1, "ERROR: Set scheduler failed\n");
    exit();
  }
  rc = fork();
  
  if (rc == -1) {
    printf(1, "ERROR: fork failed\n");
    exit();
  }

  if (rc == 0) {
    setscheduler(getpid(), SCHED_FIFO, 1);
    printf(1, "2");
    workfunk(2, "b");
    printf(1, "B\n");

    exit();
  } else {
    printf(1, "1");
    workfunk(2, "a");
    printf(1, "A\n");

  }

  exit();
}
