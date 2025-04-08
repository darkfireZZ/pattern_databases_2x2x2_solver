
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../cube.h"

#define NUM_CUBES 50

int main(void)
{
    Cube cubes[NUM_CUBES];
    Cube solved;
    uint8_t *solution;
    clock_t start, end, total;
    double time;
    int i;

    cube_init();

    srand(42);

    for (i = 0; i < NUM_CUBES; i++) {
        cubes[i] = cube_rand();
    }

    total = 0;
    for (i = 0; i < NUM_CUBES; i++) {
        start = clock();
        solution = cube_solve(cubes[i]);
        end = clock();
        total += end - start;

        sequence_print(solution, stdout);
        fprintf(stdout, "\n");
        if (!cube_equals(solved, IDENTITY_CUBE)) {
            fprintf(stderr, "Cube %d is not solved!\n", i);
        }
    }

    time = (double)total / CLOCKS_PER_SEC;

    printf("Time taken to solve %d cubes: %f seconds\n", NUM_CUBES, time);

    return 0;
}

