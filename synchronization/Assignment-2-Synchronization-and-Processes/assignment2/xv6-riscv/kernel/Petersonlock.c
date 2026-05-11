// kernel/petersonlock.c
#include "types.h"
#include "param.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "Petersonlock.h"

#define UNUSED 0
#define USED 1

struct peterson_lock locks[MAX_LOCKS];

void init_peterson_locks(void) {
  for (int i = 0; i < MAX_LOCKS; i++) {
    locks[i].used = UNUSED;
    locks[i].flag[0] = 0;
    locks[i].flag[1] = 0;
    locks[i].turn = 0;
  }
}

// Allocate a free lock and initialize it
int peterson_create(void) {
  for (int i = 0; i < MAX_LOCKS; i++) {
    if (__sync_lock_test_and_set(&locks[i].used, USED) == UNUSED) {
      __sync_synchronize();
      locks[i].flag[0] = 0;
      locks[i].flag[1] = 0;
      locks[i].turn = 0;
      return i;
    }
  }
  return -1;  // No available lock
}

// Acquire the lock (role = 0 or 1)
int peterson_acquire(int lock_id, int role) {
  if (lock_id < 0 || lock_id >= MAX_LOCKS || role < 0 || role > 1 || locks[lock_id].used != USED)
    return -1;

  int other = 1 - role;
  __sync_lock_test_and_set(&locks[lock_id].flag[role], 1);
  __sync_lock_test_and_set(&locks[lock_id].turn, other);
  __sync_synchronize();

  while (__sync_synchronize(), locks[lock_id].flag[other] && locks[lock_id].turn == other)
    ; // spin

  return 0;
}

// Release the lock (role = 0 or 1)
int peterson_release(int lock_id, int role) {
  if (lock_id < 0 || lock_id >= MAX_LOCKS || role < 0 || role > 1 || locks[lock_id].used != USED)
    return -1;

  __sync_synchronize();
  __sync_lock_release(&locks[lock_id].flag[role]);
  return 0;
}

// Destroy the lock
int peterson_destroy(int lock_id) {
  if (lock_id < 0 || lock_id >= MAX_LOCKS || locks[lock_id].used != USED)
    return -1;

  locks[lock_id].flag[0] = 0;
  locks[lock_id].flag[1] = 0;
  locks[lock_id].turn = 0;
  __sync_synchronize();
  __sync_lock_release(&locks[lock_id].used);

  return 0;
}
