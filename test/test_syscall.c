#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <stdio.h>

#define __NR_process_stat 454

struct process_stats {
  unsigned long minor_faults;
  unsigned long major_faults;
  unsigned long num_threads;
  unsigned long ctxt_swtch_vol;
  unsigned long ctxt_swtch_invol;
} stats;

int main(int argc, char *argv[]) {
  long res = syscall(__NR_process_stat, &stats, 349);

  if (res == -1) {
    printf("Error: %s (errno=%d)\n", strerror(errno), errno);
    return -1;
  }

  printf("Minor faults: %lu\n", stats.minor_faults);
  printf("Major faults: %lu\n", stats.major_faults);
  printf("Threads: %lu\n", stats.num_threads);
  printf("Voluntary context switches: %lu\n", stats.ctxt_swtch_vol);
  printf("Involuntary context switches: %lu\n", stats.ctxt_swtch_invol);

  return 0;
}
