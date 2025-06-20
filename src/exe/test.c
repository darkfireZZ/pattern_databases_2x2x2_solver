
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../cube.h"
#include "../test/test_helpers.h"

static int
move_inverse_test(void)
{
    ASSERT(move_inverse(U1) == U3);
    ASSERT(move_inverse(U2) == U2);
    ASSERT(move_inverse(U3) == U1);
    ASSERT(move_inverse(R1) == R3);
    ASSERT(move_inverse(R2) == R2);
    ASSERT(move_inverse(R3) == R1);
    ASSERT(move_inverse(F1) == F3);
    ASSERT(move_inverse(F2) == F2);
    ASSERT(move_inverse(F3) == F1);
    return 1;
}

static int
sequence_equals_test(void)
{
    uint8_t seq1[] = { R1, U1, R3, U3, F2, SEQUENCE_END };
    uint8_t seq2[] = { R1, U1, R3, U3, F2, SEQUENCE_END };
    uint8_t seq3[] = { R1, U1, R3, U3, SEQUENCE_END };
    ASSERT(sequence_equals(seq1, seq1));
    ASSERT(sequence_equals(seq2, seq2));
    ASSERT(sequence_equals(seq3, seq3));
    ASSERT(sequence_equals(seq1, seq2));
    ASSERT(!sequence_equals(seq1, seq3));
    ASSERT(!sequence_equals(seq2, seq3));
    return 1;
}

static int
sequence_inverse_test(void)
{
    uint8_t sequence[] = {
        R1, U1, R3, U3, R3, F1, R2, U3, R3, U3, R1, U1, R3, F3, SEQUENCE_END
    };
    uint8_t expected[] = {
        F1, R1, U3, R3, U1, R1, U1, R2, F3, R1, U1, R1, U3, R3, SEQUENCE_END
    };
    uint8_t *actual = sequence_inverse(sequence);
    if (sequence_equals(actual, expected)) {
        return 1;
    } else {
        fprintf(stderr, "Expected: ");
        sequence_print(expected, stderr);
        fprintf(stderr, "\nGot: ");
        sequence_print(actual, stderr);
        fprintf(stderr, "\n");
        return 0;
    }
}

static int
permutation_encode_identity(void)
{
    return permutation_encode(IDENTITY_PERMUTATION) == 0;
}

static int
permutation_decode_identity(void)
{
    char decoded[7];
    permutation_decode(0, decoded);
    return memcmp(decoded, IDENTITY_PERMUTATION, 7) == 0;
}

static int
permutation_encode_decode_bijective(void)
{
    char decoded[7];
    for (uint16_t perm = 0; perm < NUM_PERMUTATIONS; ++perm) {
        permutation_decode(perm, decoded);
        uint16_t encoded = permutation_encode(decoded);
        if (encoded != perm) {
            return 0;
        }
    }
    return 1;
}

static int
orientation_encode_identity(void)
{
    return orientation_encode(IDENTITY_ORIENTATION) == 0;
}

static int
orientation_decode_identity(void)
{
    char decoded[7];
    orientation_decode(0, decoded);
    return memcmp(decoded, IDENTITY_ORIENTATION, 7) == 0;
}

static int
orientation_encode_decode_bijective(void)
{
    char decoded[7];
    for (uint16_t orient = 0; orient < NUM_ORIENTATIONS; ++orient) {
        orientation_decode(orient, decoded);
        uint16_t encoded = orientation_encode(decoded);
        if (encoded != orient) {
            return 0;
        }
    }
    return 1;
}

static int
identity_equals_identity(void)
{
    return cube_equals(IDENTITY_CUBE, IDENTITY_CUBE);
}

static int
cube_equals_test(void)
{
    Cube cubes[4] = { IDENTITY_CUBE, U_CUBE, R_CUBE, F_CUBE };
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (cube_equals(cubes[i], cubes[j]) != (i == j)) {
                return 0;
            }
        }
    }
    return 1;
}

static int
square_identity_cube(void)
{
    Cube cube = cube_multiply(IDENTITY_CUBE, IDENTITY_CUBE);
    return cube_equals(cube, IDENTITY_CUBE);
}

static int
identity_order_1(void)
{
    return cube_order(IDENTITY_CUBE) == 1;
}

static int
base_moves_order_4(void)
{
    return cube_order(U_CUBE) == 4
        && cube_order(R_CUBE) == 4
        && cube_order(F_CUBE) == 4;
}

static int
sexy_move_order_6(void)
{
    Cube sexy = IDENTITY_CUBE;
    sexy = cube_multiply(R_CUBE, sexy);
    sexy = cube_multiply(U_CUBE, sexy);
    sexy = cube_multiply(R_CUBE, sexy);
    sexy = cube_multiply(R_CUBE, sexy);
    sexy = cube_multiply(R_CUBE, sexy);
    sexy = cube_multiply(U_CUBE, sexy);
    sexy = cube_multiply(U_CUBE, sexy);
    sexy = cube_multiply(U_CUBE, sexy);
    return cube_order(sexy) == 6;
}

static int
rf_order_15(void)
{
    Cube rf = IDENTITY_CUBE;
    rf = cube_multiply(R_CUBE, rf);
    rf = cube_multiply(F_CUBE, rf);
    return cube_order(rf) == 15;
}

static int
uf_order_15(void)
{
    Cube uf = IDENTITY_CUBE;
    uf = cube_multiply(U_CUBE, uf);
    uf = cube_multiply(F_CUBE, uf);
    return cube_order(uf) == 15;
}

static int
move_and_inverse_move(void)
{
    Cube cube = IDENTITY_CUBE;
    for (int face = 0; face < 3; face++) {
        for (int turns = 0; turns < 3; turns++) {
            int move = face * 3 + turns;
            int inv_move = face * 3 + (2 - turns);
            cube = cube_move(cube, move);
            cube = cube_move(cube, inv_move);
            if (!cube_equals(cube, IDENTITY_CUBE)) {
                return 0;
            }
        }
    }
    return 1;
}

static int
multiply_consistent_with_move_tables(void)
{
    Cube rufuurrr_mult = IDENTITY_CUBE;
    rufuurrr_mult = cube_multiply(R_CUBE, rufuurrr_mult);
    rufuurrr_mult = cube_multiply(U_CUBE, rufuurrr_mult);
    rufuurrr_mult = cube_multiply(F_CUBE, rufuurrr_mult);
    rufuurrr_mult = cube_multiply(U_CUBE, rufuurrr_mult);
    rufuurrr_mult = cube_multiply(U_CUBE, rufuurrr_mult);
    rufuurrr_mult = cube_multiply(R_CUBE, rufuurrr_mult);
    rufuurrr_mult = cube_multiply(R_CUBE, rufuurrr_mult);
    rufuurrr_mult = cube_multiply(R_CUBE, rufuurrr_mult);

    Cube rufuurrr_move = IDENTITY_CUBE;
    rufuurrr_move = cube_move(rufuurrr_move, R1);
    rufuurrr_move = cube_move(rufuurrr_move, U1);
    rufuurrr_move = cube_move(rufuurrr_move, F1);
    rufuurrr_move = cube_move(rufuurrr_move, U2);
    rufuurrr_move = cube_move(rufuurrr_move, R3);

    return cube_equals(rufuurrr_mult, rufuurrr_move);
}

static int
zajder_world_record(void)
{
    // At the time I wrote this test (2025-03-01), this was the world record
    // for the 2x2x2 Rubik's Cube.
    int sequence[28] = {
        // scramble
        U1, U1, U1,
        R1, R1, R1,
        F1, F1, F1,
        R1, R1,
        U1, U1, U1,
        R1, R1, R1,
        U1, U1, U1,
        F1,
        R1,
        U1,
        R1,
        // solution
        R1,
        F1,
        R1,
        F1,
    };

    Cube cube = IDENTITY_CUBE;

    // First, we test `cube_multiply`.
    Cube moves[9] = {
        U_CUBE, IDENTITY_CUBE, IDENTITY_CUBE,
        R_CUBE, IDENTITY_CUBE, IDENTITY_CUBE,
        F_CUBE, IDENTITY_CUBE, IDENTITY_CUBE,
    };
    cube = cube_multiply(moves[sequence[0]], cube);
    for (int i = 1; i < 28; i++) {
        if (cube_equals(cube, IDENTITY_CUBE)) {
            return 0;
        }
        cube = cube_multiply(moves[sequence[i]], cube);
    }
    if (!cube_equals(cube, IDENTITY_CUBE)) {
        return 0;
    }


    // Then, we also test `cube_move`.
    cube = cube_move(cube, sequence[0]);
    for (int i = 1; i < 28; i++) {
        if (cube_equals(cube, IDENTITY_CUBE)) {
            return 0;
        }
        cube = cube_move(cube, sequence[i]);
    }
    if (!cube_equals(cube, IDENTITY_CUBE)) {
        return 0;
    }

    return 1;
}

static int
single_move_and_apply_sequence(void)
{
    Cube move_cube, sequence_cube;
    uint8_t sequence[2];
    sequence[1] = SEQUENCE_END;
    for (uint8_t move = 0; move < NUM_MOVES; move++) {
        move_cube = cube_move(IDENTITY_CUBE, move);
        sequence[0] = move;
        sequence_cube = cube_apply_sequence(IDENTITY_CUBE, sequence);
        if (!cube_equals(move_cube, sequence_cube)) {
            return 0;
        }
    }
    return 1;
}

static int
cube_solve_identity(void)
{
    Cube cube = IDENTITY_CUBE;
    uint8_t *solution = cube_solve(cube);
    return solution[0] == SEQUENCE_END;
}

static int
solve_single_moves(void)
{
    Cube cube;
    for (int face = 0; face < 3; face++) {
        for (int turns = 0; turns < 3; turns++) {
            int move = face * 3 + turns;
            int rev_move = face * 3 + (2 - turns);
            cube = cube_move(IDENTITY_CUBE, move);
            uint8_t *solution = cube_solve(cube);
            if (solution[0] != rev_move || solution[1] != SEQUENCE_END) {
                sequence_print(solution, stderr);
                int sequence_len = sequence_length(solution);
                fprintf(stderr, "\nExpected solution length 1, got %d\n", sequence_len);
                fprintf(stderr, "Expected %d, got %d\n", rev_move, solution[0]);
                return 0;
            }
        }
    }
    return 1;
}

static int
solve_all_orientations(void)
{
    Cube cube = IDENTITY_CUBE;
    for (uint16_t orient = 0; orient < NUM_ORIENTATIONS; orient++) {
        cube.orientation = orient;
        uint8_t *solution = cube_solve(cube);
        for (int i = 0; solution[i] != SEQUENCE_END; i++) {
            if (cube_equals(cube, IDENTITY_CUBE)) {
                fprintf(stderr, "Cube solved too early\nSequence: ");
                sequence_print(solution, stderr);
                fprintf(stderr, "\n");
                cube_debug(cube, stderr);
                return 0;
            }
            cube = cube_move(cube, solution[i]);
        }
        if (!cube_equals(cube, IDENTITY_CUBE)) {
            fprintf(stderr, "Cube not solved\nSequence: ");
            sequence_print(solution, stderr);
            fprintf(stderr, "\n");
            return 0;
        }
    }
    return 1;
}

static int
solve_all_permutations(void)
{
    Cube cube = IDENTITY_CUBE;
    for (uint16_t perm = 0; perm < NUM_PERMUTATIONS; perm++) {
        cube.permutation = perm;
        uint8_t *solution = cube_solve(cube);
        for (int i = 0; solution[i] != SEQUENCE_END; i++) {
            if (cube_equals(cube, IDENTITY_CUBE)) {
                fprintf(stderr, "Cube solved too early\nSequence: ");
                sequence_print(solution, stderr);
                fprintf(stderr, "\n");
                cube_debug(cube, stderr);
                return 0;
            }
            cube = cube_move(cube, solution[i]);
        }
        if (!cube_equals(cube, IDENTITY_CUBE)) {
            fprintf(stderr, "Cube not solved\nSequence: ");
            sequence_print(solution, stderr);
            fprintf(stderr, "\n");
            return 0;
        }
    }
    return 1;
}

static int
solve_cube_rand(void)
{
    Cube cube, copy;
    uint8_t *solution, *solution_inverse;

    srand(42);
    for (int r = 0; r < 100; r++) {
        cube = cube_rand();
        solution = cube_solve(cube);

        copy = cube;
        for (int i = 0; solution[i] != SEQUENCE_END; i++) {
            copy = cube_move(copy, solution[i]);
        }
        if (!cube_equals(copy, IDENTITY_CUBE)) {
            fprintf(stderr, "Cube not solved\nSequence: ");
            sequence_print(solution, stderr);
            fprintf(stderr, "\n");
            cube_debug(cube, stderr);
            return 0;
        }

        solution_inverse = sequence_inverse(solution);
        for (int i = 0; solution_inverse[i] != SEQUENCE_END; i++) {
            copy = cube_move(copy, solution_inverse[i]);
        }
        if (!cube_equals(copy, cube)) {
            return 0;
        }
    }

    return 1;
}


int
main(void)
{
    cube_init();

    TEST(move_inverse_test);
    TEST(sequence_equals_test);
    TEST(sequence_inverse_test);
    TEST(permutation_encode_identity);
    TEST(permutation_decode_identity);
    TEST(permutation_encode_decode_bijective);
    TEST(orientation_encode_identity);
    TEST(orientation_decode_identity);
    TEST(orientation_encode_decode_bijective);
    TEST(identity_equals_identity);
    TEST(cube_equals_test);
    TEST(square_identity_cube);
    TEST(identity_order_1);
    TEST(base_moves_order_4);
    TEST(sexy_move_order_6);
    TEST(rf_order_15);
    TEST(uf_order_15);
    TEST(multiply_consistent_with_move_tables);
    TEST(move_and_inverse_move);
    TEST(zajder_world_record);
    TEST(single_move_and_apply_sequence);
    TEST(cube_solve_identity);
    TEST(solve_single_moves);
    TEST(solve_all_orientations);
    TEST(solve_all_permutations);
    TEST(solve_cube_rand);

    fprintf(stderr, "\033[32mAll tests passed.\033[0m\n");
    return EXIT_SUCCESS;
}

