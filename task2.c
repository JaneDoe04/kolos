#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        return 1;
    }

    int N = atoi(argv[1]);

    for (int i = 0; i < N; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            printf("[Potomek] PID: %d, PPID: %d\n", getpid(), getppid());
            exit(i);
        }
    }

    for (int i = 0; i < N; i++) {
        int status;
        pid_t child_pid = wait(&status);
        if (WIFEXITED(status)) {
            printf("[Rodzic] Potomek %d zakonczony statusem: %d\n", child_pid, WEXITSTATUS(status));
        }
    }

    return 0;
}
