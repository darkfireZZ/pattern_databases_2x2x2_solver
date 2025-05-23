
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../cube.h"

#define WARMUP_RUNS 5
#define RUNS 50
#define TOTAL_COUNT WARMUP_RUNS + RUNS

// Benchmarks the performance of the solver.
//
// First, does a couple of warm-up runs.
// All solutions are printed to stdout to ensure the compiler does not optimize
// the code away, because the solutions are never used (also for warm-up runs).
// In the end, outputs a summary.
int main(void)
{
    Cube cubes[TOTAL_COUNT];
    Cube solved;
    uint8_t *solution;
    clock_t start, end, total;
    double time;
    int i;

    cube_init();

    srand(42);

    for (i = 0; i < TOTAL_COUNT; i++) {
        cubes[i] = cube_rand();
    }

    for (i = 0; i < WARMUP_RUNS; i++) {
        solution = cube_solve(cubes[i]);
        printf("(warm-up) solution: ");
        sequence_print(solution, stdout);
        printf("\n");
    }

    total = 0;
    for (i = WARMUP_RUNS; i < TOTAL_COUNT; i++) {
        start = clock();
        solution = cube_solve(cubes[i]);
        end = clock();
        total += end - start;

        time = (double)(end - start) / CLOCKS_PER_SEC;
        printf("time: %.2es, solution: ", time);
        sequence_print(solution, stdout);
        fprintf(stdout, "\n");
        if (!cube_equals(solved, IDENTITY_CUBE)) {
            fprintf(stderr, "Cube %d is not solved!\n", i);
        }
    }

    time = (double)total / CLOCKS_PER_SEC;

    printf("Time taken to solve %d cubes: %f seconds\n", RUNS, time);

    return 0;
}

