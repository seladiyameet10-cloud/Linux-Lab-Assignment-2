#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <time.h>

#define NUM_CHILDREN 3
#define TIMEOUT_SECONDS 4

pid_t child_pids[NUM_CHILDREN];
time_t start_times[NUM_CHILDREN];

void sigchld_handler(int sig) {
    int status; pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0)
        printf("[Parent] Reaped child PID %d (zombie avoided)\n", pid);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGCHLD, &sa, NULL);

    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            int work_time = (i == 1) ? 15 : 2;
            printf("[Child] PID %d starting\n", getpid());
            sleep(work_time);
            printf("[Child] PID %d finished\n", getpid());
            exit(0);
        } else {
            child_pids[i] = pid;
            start_times[i] = time(NULL);
            printf("[Parent] Created child PID %d\n", pid);
        }
    }

    int active = NUM_CHILDREN;
    while (active > 0) {
        sleep(1);
        active = 0;
        for (int i = 0; i < NUM_CHILDREN; i++) {
            if (child_pids[i] <= 0) continue;
            if (kill(child_pids[i], 0) == 0) {
                active++;
                time_t elapsed = time(NULL) - start_times[i];
                if (elapsed >= TIMEOUT_SECONDS) {
                    printf("[Parent] Child PID %d unresponsive after %lds - sending SIGTERM\n", child_pids[i], (long)elapsed);
                    kill(child_pids[i], SIGTERM);
                    sleep(1);
                    if (kill(child_pids[i], 0) == 0) {
                        printf("[Parent] Child PID %d ignored SIGTERM - sending SIGKILL\n", child_pids[i]);
                        kill(child_pids[i], SIGKILL);
                    }
                    child_pids[i] = -1;
                }
            }
        }
    }
    sleep(1);
    printf("[Parent] Done.\n");
    return 0;
}
