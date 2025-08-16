// sum.c
// Uso: ./sum <inicio> <fin>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <inicio> <fin>\n", argv[0]);
        return EXIT_FAILURE;
    }

    long long a = atoll(argv[1]);
    long long b = atoll(argv[2]);
    if (a > b) { long long tmp = a; a = b; b = tmp; }

    int fds[2];
    if (pipe(fds) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        close(fds[0]);
        long long sum = 0;
        for (long long i = a; i <= b; i++) sum += i;
        write(fds[1], &sum, sizeof(sum));
        close(fds[1]);
        _exit(0);
    } else {
        close(fds[1]);
        wait(NULL);
        long long result;
        read(fds[0], &result, sizeof(result));
        close(fds[0]);
        printf("Suma de [%lld, %lld] = %lld\n", a, b, result);
    }
    return 0;
}
