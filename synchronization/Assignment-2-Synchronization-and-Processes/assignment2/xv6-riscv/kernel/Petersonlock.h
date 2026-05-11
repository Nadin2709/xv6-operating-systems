#ifndef _PETERSONLOCK_H_
#define _PETERSONLOCK_H_

#define MAX_LOCKS 15

struct peterson_lock {
  volatile int flag[2];
  volatile int turn;
  int used;
};
void init_peterson_locks(void);
int peterson_create(void);
int peterson_acquire(int lock_id, int role);
int peterson_release(int lock_id, int role);
int peterson_destroy(int lock_id);

#endif
