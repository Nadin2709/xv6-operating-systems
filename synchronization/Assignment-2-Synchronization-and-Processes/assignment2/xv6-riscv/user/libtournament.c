#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int current_proc; //the current process (0 to N-1)            
int lock_count = 0;      
int *lock_array = 0;           
int levels = 0;

////////////////////////////////////////////////////////////////////////////////////////////////
int tournament_create(int processes) {
  if(processes <= 0 || (processes & (processes - 1)) != 0 || processes > 16) {
    return -1;
  }

  current_proc = -1;

  //tree depth - computin log2 processes
  int depth = 0;
  for(int temp = processes; temp > 1; temp >>= 1) {
    depth++;
  }

  levels = depth;
  lock_count = processes - 1;

  lock_array = malloc(lock_count * sizeof(int));
  if(!lock_array){
    return -1;
  }

  //peterson lock
  for(int i = 0; i < lock_count; i++) {
    lock_array[i] = peterson_create();
    if(lock_array[i] < 0){
       return -1;
    }
  }

  //fork the processes
  int i = 0;
  while (i < processes - 1) {
    int pid = fork();
    if (pid < 0)
      return -1;
    if (pid == 0) {
      current_proc = i + 1;
      break;
    }
    i++;
  }

  if (current_proc == -1){ 
    current_proc = 0;
  }

  return current_proc;
}

///////////////////////////////////////////////////////////////////////////////////
int tournament_acquire(void) {
  if (levels <= 0 || current_proc < 0 || !lock_array ){
    return -1;
  }

  int lvl = levels - 1;
  while (lvl >= 0) {
    int subtree_index = current_proc >> (levels - lvl);
    int lock_index = subtree_index + (1 << lvl) - 1;

    int shift = levels - lvl - 1;
    int role = (current_proc >> shift) & 1;

    if(peterson_acquire(lock_array[lock_index], role) < 0){
      return -1;
    }
    lvl--;
  }

  return 0;
}

//////////////////////////////////////////////////////////////////////
int tournament_release(void) {
  if (!lock_array || current_proc < 0 || levels <= 0){
    return -1;
  }

  int lvl = 0;
  while (lvl < levels) {
    int subtree_index = current_proc >> (levels - lvl);
    int lock_index = subtree_index + (1 << lvl) - 1;
    
    int shift = levels - lvl - 1;
    int role = (current_proc >> shift) & 1;

    if (peterson_release(lock_array[lock_index], role) < 0){
      return -1;
    }
    lvl++;
  }

  return 0;
}
