#include "minitalk.h"

void    handler(int signum, siginfo_t *info, void *context)
{
    (void)context;
    static unsigned char c;
    static int bit_count;

    if(signum == SIGUSR2)
        c = (c << 1) | 1;
    else
        c = c << 1;
    bit_count++;
    if(bit_count == 8)
    {
        if(c == '\0')
            write(1, "\n", 1);
        else
            write(1, &c, 1);
        bit_count = 0;
        c = 0;
    }
    kill(info->si_pid, SIGUSR1);
    usleep(10);

}
int main()
{
    pid_t pid;
    struct sigaction sa;

    pid = getpid();
    printf("server pid : %d\n",pid);

    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);
    while(1)
        pause();
}