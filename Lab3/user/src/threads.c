#include "threads.h"
#include "atomics.h"
#include "user.h"
#include "free_stack_and_exit.h"

int thread_create(void *(*start_routine)(void *), void *arg) {
  void *thread_stack = malloc(4096);
  if (thread_stack == 0) {
    free(thread_stack);
    return -1;
  }

  int pid = clone(thread_stack, 4096);
  if (pid < 0) {
    free(thread_stack);
    return -1;
  }

  if (pid == 0) {
    (*start_routine)(arg);
    free_stack_and_exit(thread_stack);
  }
  return pid;
}

int thread_wait(int pid) {
  if (waitpid(pid) < 0)
    return -1;
  else
    return pid;
}

int spinlock_init(struct spinlock* s) {
  if (!s) {
    return -1;
  }
  atomic_init(&s->locked, 0);

  return 0;
}

int spinlock_acquire(struct spinlock* s) {
  if (!s) {
    return -1;
  }

  while (atomic_exchange_explicit(&s->locked, 1, memory_order_acq_rel) != 0)
    ;

  return 0;
}

int spinlock_release(struct spinlock* s) {
  atomic_store_explicit(&s->locked, 0, memory_order_release);
  return 0;
}

int mutex_init(struct mutex* m) {
  if (!m)
    return -1;

  m->chan = &m;

  return 0;
}

int mutex_acquire(struct mutex* m) {
  while (atomic_exchange_explicit(&m->channelLock, 1, memory_order_acq_rel) != 0)
    ;
  if(m->locked == 0) {
    m->locked = 1;
    m->channelLock = 0;
  } else {
    setpark(m->chan);
    m->channelLock = 0;
    park(m->chan);
  }
  return 0;
}

int mutex_release(struct mutex* m) {
  while (atomic_exchange_explicit(&m->channelLock, 1, memory_order_acq_rel) != 0)
    ;
  if (!unpark(m->chan)) {
    m->locked = 0;
  }
  m->channelLock = 0;
  return 0;
}

int cond_init(struct condvar *cond) {
  if (!cond)
    return -1;

  cond->chan = &cond;

  return 0;
}

int cond_wait(struct condvar *cond, struct mutex *m) {
  while (atomic_exchange_explicit(&cond->channelLock, 1, memory_order_acq_rel) != 0)
    ;
  if (&cond->val == 0) {
    mutex_acquire(m);
    cond->val = 1;
    cond->channelLock = 0;
  } else {
    mutex_release(m);
    setpark(cond->chan);
    cond->channelLock = 0;
    park(cond->chan);
  }
  return 0;
}

int cond_signal(struct condvar *cond) {
  if (!cond)
    return -1;
  if (!unpark(cond->chan)) {
    cond->val = 0;
  }
  cond->channelLock = 0;
  return 0;
}
