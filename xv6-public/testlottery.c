#include "types.h"
#include "stat.h"
#include "user.h"
#include "pstat.h"


void heavy_computation(void) {
  volatile int x = 0;
  while (1) {
    x += 1;
  }
}

int main(void) {
  int tickets[3] = {10, 20, 30};
  int pids[3];
  int i;

  printf(1, "Starting Lottery Scheduler Benchmark...\n");

  for (i = 0; i < 3; i++) {
    int pid = fork();
    if (pid < 0) {
      printf(1, "Fork failed!\n");
      exit();
    } else if (pid == 0) {
      // Child process: set tickets and start spinning
      settickets(tickets[i]);
      heavy_computation();
      exit();
    } else {
      // Parent process tracks child PIDs
      pids[i] = pid;
    }
  }

  // Let children run for 500 system ticks (approx 5 seconds)
  sleep(500);

  // Read process statistics
  struct pstat st;
  if (getpinfo(&st) < 0) {
    printf(1, "getpinfo failed!\n");
  } else {
    printf(1, "\n--- RESULTS ---\n");
    printf(1, "PID\tTickets\tTicks Accumulated\n");
    
    // Find our specific children in the pstat table
    int j;
    for (i = 0; i < 3; i++) {
      for (j = 0; j < NPROC; j++) {
        if (st.inuse[j] && st.pid[j] == pids[i]) {
          printf(1, "%d\t%d\t%d\n", st.pid[j], st.tickets[j], st.ticks[j]);
          break;
        }
      }
    }
  }

  // Clean up children
  for (i = 0; i < 3; i++) {
    kill(pids[i]);
    wait();
  }

  printf(1, "Benchmark Finished.\n");
  exit();
}