// adder.c
// Uso: cat numeros.txt | ./adder
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <math.h>

int main(void) {
    long long *nums = NULL;
    size_t capacity = 0, count = 0;
    long long val;
    while (scanf("%lld", &val) == 1) {
        if (count >= capacity) {
            capacity = capacity ? capacity * 2 : 16;
            nums = realloc(nums, capacity * sizeof(long long));
        }
        nums[count++] = val;
    }
    if (count == 0) {
        fprintf(stderr, "No hay números\n");
        free(nums);
        return EXIT_FAILURE;
    }

    int num_children = (int)ceil(count / 3.0);
    int pipes[num_children][2];

    for (int c = 0; c < num_children; c++) {
        pipe(pipes[c]);
        pid_t pid = fork();
        if (pid == 0) {
            close(pipes[c][0]);
            size_t start = c * 3;
            size_t end = start + 3;
            if (end > count) end = count;
            long long sum = 0;
            for (size_t i = start; i < end; i++) sum += nums[i];
            write(pipes[c][1], &sum, sizeof(sum));
            close(pipes[c][1]);
            free(nums);
            _exit(0);
        } else {
            close(pipes[c][1]);
        }
    }

    long long total = 0;
    for (int c = 0; c < num_children; c++) {
        long long part;
        read(pipes[c][0], &part, sizeof(part));
        close(pipes[c][0]);
        total += part;
        wait(NULL);
    }

    printf("Suma total: %lld\n", total);
    free(nums);
    return EXIT_SUCCESS;
}
