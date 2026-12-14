#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <sched.h>
#include <stdlib.h>
int main()
{
    cpu_set_t set;
    int cpu;
    CPU_ZERO(&set);
    CPU_SET(0, &set);
    CPU_SET(1, &set);
    if (sched_setaffinity(0, sizeof(set), &set) == -1)
    {
        perror("sched_setaffinity");
        return 1;
    }
    printf("Process is restricted to CPU 0 and CPU 1\n");
    for (int i = 0; i < 10; i++)
    {
        cpu = sched_getcpu();
        if (cpu == -1)
        {
            perror("sched_getcpu");
            return 1;
        }
        printf("Process is running on CPU: %d\n", cpu);
        sleep(1);
    }
    return 0;
}
