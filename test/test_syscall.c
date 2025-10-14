#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <stdio.h>
#include <stdlib.h>

#define __NR_process_stat 454

struct process_stats {
  unsigned long minor_faults;
  unsigned long major_faults;
  unsigned long num_threads;
  unsigned long ctxt_swtch_vol;
  unsigned long ctxt_swtch_invol;

  // scheduling information
  int policy;
  int priority;
  unsigned long runtime;
  int cpu;
} stats;

int main(int argc, char *argv[]) {
  long p = strtol(argv[1], NULL, 10);
  printf("Process: %ld\n\n", p);

  long res = syscall(__NR_process_stat, &stats, p);

  if (res == -1) {
    printf("Error: %s (errno=%d)\n", strerror(errno), errno);
    return -1;
  }

  printf("Minor faults: %lu\n", stats.minor_faults);
  printf("Major faults: %lu\n", stats.major_faults);
  printf("Threads: %lu\n", stats.num_threads);
  printf("Voluntary context switches: %lu\n", stats.ctxt_swtch_vol);
  printf("Involuntary context switches: %lu\n", stats.ctxt_swtch_invol);

  printf("Policy: %d\n", stats.policy);
  printf("Priority: %d\n", stats.priority);
  printf("Runtime: %lu\n", stats.runtime);
  printf("CPU: %d\n", stats.cpu);
  return 0;
}
