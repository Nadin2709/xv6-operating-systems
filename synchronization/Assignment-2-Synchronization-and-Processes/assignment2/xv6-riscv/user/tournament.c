#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("error: tournament dosent have processes number\n");
    exit(1);}

  int num = atoi(argv[1]);
  int tournament_id = tournament_create(num);
  if (tournament_id < 0) {
    fprintf(2, "error: the tournament didnt start\n");
    exit(1);}

  //getting the lock
  if (tournament_acquire() < 0) {
    fprintf(2, "error: the process number %d couldnt have the lock\n", num);
    exit(1);}
  printf("the process with the tournament id %d and with PID %d is in a critical section\n", tournament_id, getpid());
  
  //releasing the lock
  if (tournament_release() < 0) {
    printf("error: process number %d didnt release the lock\n", tournament_id);
    exit(1);}

  exit(0);
}