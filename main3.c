#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void child_process();

int main (){
  int pid;
  int i; 
  
  for (i = 0; i < 2; i++){
    pid = fork();
    if (pid == 0) 
      child_process();
    else if (pid < 0) 
      exit(1);
  }

  for (i = 0; i < 2; i++){
    int status;
    int completed_pid = wait(&status);
    printf("Child Pid: %d has completed\n", completed_pid);
  }
  
  return 0;
}

void child_process(){
  int pid = getpid();
  int parent_pid = getppid();
  srandom(pid % 42); 
  int n = 1 + (random() % 30);
  int i;
  
  for (i = 0; i < n; i++){
    int time = 1 + (random() % 10);
    printf("Child Pid: %d is going to sleep!\n", pid);
    sleep(time); 
  }
  
  printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", pid, parent_pid);
  exit(0);
}