
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/param.h>

#include "cube.h"

char IDENTITY_PERMUTATION[7] = { URF, ULF, ULB, URB, DRF, DLF, DRB };
                          // = { 0, 1, 2, 3, 4, 5, 6 };
char IDENTITY_ORIENTATION[7] = { 0, 0, 0, 0, 0, 0, 0 };

static char PERMUTATION_NAMES[7][4] = {
    "URF", "ULF", "ULB", "URB", "DRF", "DLF", "DRB"
};

char U_PERMUTATION[7] = { URB, URF, ULF, ULB, DRF, DLF, DRB };
char U_ORIENTATION[7] = { 0, 0, 0, 0, 0, 0, 0 };
char R_PERMUTATION[7] = { DRF, ULF, ULB, URF, DRB, DLF, URB };
char R_ORIENTATION[7] = { 2, 0, 0, 1, 1, 0, 2 };
char F_PERMUTATION[7] = { ULF, DLF, ULB, URB, URF, DRF, DRB };
char F_ORIENTATION[7] = { 1, 2, 0, 0, 2, 1, 0 };

Cube IDENTITY_CUBE = {
    .permutation = 0,
    .orientation = 0
};
Cube U_CUBE;
Cube R_CUBE;
Cube F_CUBE;

static uint16_t PERMUTATION_TABLE[NUM_PERMUTATIONS * NUM_MOVES];
static uint16_t ORIENTATION_TABLE[NUM_ORIENTATIONS * NUM_MOVES];

#ifdef PATTERN_DATABASE
static char PERMUTATION_PATTERN_DATABASE[NUM_PERMUTATIONS];
static char ORIENTATION_PATTERN_DATABASE[NUM_ORIENTATIONS];
#endif /* PATTERN_DATABASE */

static uint16_t FACTORIAL[8] = { 1, 1, 2, 6, 24, 120, 720, 5040 };

static void
rotate_left(char *arr, int start, int end)
{
    char temp = arr[start];
    for (int i = start; i < end - 1; i++) {
        arr[i] = arr[i + 1];
    }
    arr[end - 1] = temp;
}

static void
init_permutation_move_table(void)
{
    Cube cube = IDENTITY_CUBE;
    Cube faces[3] = { U_CUBE, R_CUBE, F_CUBE };
    for (uint16_t perm = 0; perm < NUM_PERMUTATIONS; perm++) {
        for (int face = 0; face < 3; face++) {
            cube.permutation = perm;
            for (int twist = 0; twist < 3; twist++) {
                cube = cube_multiply(faces[face], cube);
                PERMUTATION_TABLE[perm * NUM_MOVES + face * 3 + twist] = cube.permutation;
            }
        }
    }
}

static void
init_orientation_move_table(void)
{
    Cube cube = IDENTITY_CUBE;
    Cube faces[3] = { U_CUBE, R_CUBE, F_CUBE };
    for (uint16_t ori = 0; ori < NUM_ORIENTATIONS; ori++) {
        for (int face = 0; face < 3; face++) {
            cube.orientation = ori;
            for (int twist = 0; twist < 3; twist++) {
                cube = cube_multiply(faces[face], cube);
                ORIENTATION_TABLE[ori * NUM_MOVES + face * 3 + twist] = cube.orientation;
            }
        }
    }
}

#ifdef PATTERN_DATABASE

// This value was found experimentally
#define PERMUTATION_MAX_DEPTH 7

static void
init_permutation_pattern_database_recursive(Cube cube, int prev_face, char depth)
{
    if (PERMUTATION_PATTERN_DATABASE[cube.permutation] > depth) {
        PERMUTATION_PATTERN_DATABASE[cube.permutation] = depth;
    } else if (PERMUTATION_PATTERN_DATABASE[cube.permutation] <= depth) {
        return;
    }

    if (depth == PERMUTATION_MAX_DEPTH) {
        return;
    }

    for (int face = 0; face < 3; face++) {
        if (prev_face == face) {
            continue;
        }
        for (int turns = 0; turns < 3; turns++) {
            Cube next_cube = cube_move(cube, face * 3 + turns);
            init_permutation_pattern_database_recursive(next_cube, face, depth + 1);
        }
    }
}

static void
init_permutation_pattern_database(void)
{
    for (uint16_t perm = 0; perm < NUM_PERMUTATIONS; perm++) {
        PERMUTATION_PATTERN_DATABASE[perm] = PERMUTATION_MAX_DEPTH + 1;
    }
    init_permutation_pattern_database_recursive(IDENTITY_CUBE, 3 /* we pass in a face that does not exist */, 0);
    // Verify that all possible permutations have been visited
    for (uint16_t perm = 0; perm < NUM_PERMUTATIONS; perm++) {
        assert(PERMUTATION_PATTERN_DATABASE[perm] <= PERMUTATION_MAX_DEPTH);
    }
}

#undef PERMUTATION_MAX_DEPTH

#define ORIENTATION_MAX_DEPTH 6

static void
init_orientation_pattern_database_recursive(Cube cube, int prev_face, char depth)
{
    if (ORIENTATION_PATTERN_DATABASE[cube.orientation] > depth) {
        ORIENTATION_PATTERN_DATABASE[cube.orientation] = depth;
    } else if (ORIENTATION_PATTERN_DATABASE[cube.orientation] <= depth) {
        return;
    }

    if (depth == ORIENTATION_MAX_DEPTH) {
        return;
    }

    for (int face = 0; face < 3; face++) {
        if (prev_face == face) {
            continue;
        }
        for (int turns = 0; turns < 3; turns++) {
            Cube next_cube = cube_move(cube, face * 3 + turns);
            init_orientation_pattern_database_recursive(next_cube, face, depth + 1);
        }
    }
}

static void
init_orientation_pattern_database(void)
{
    for (uint16_t perm = 0; perm < NUM_ORIENTATIONS; perm++) {
        ORIENTATION_PATTERN_DATABASE[perm] = ORIENTATION_MAX_DEPTH + 1;
    }
    init_orientation_pattern_database_recursive(IDENTITY_CUBE, 3 /* we pass in a face that does not exist */, 0);
    // Verify that all possible orientations have been visited
    for (uint16_t perm = 0; perm < NUM_ORIENTATIONS; perm++) {
        assert(ORIENTATION_PATTERN_DATABASE[perm] <= ORIENTATION_MAX_DEPTH);
    }
}

#undef ORIENTATION_MAX_DEPTH

#endif /* PATTERN_DATABASE */

void
cube_init()
{
    U_CUBE.permutation = permutation_encode(U_PERMUTATION);
    U_CUBE.orientation = orientation_encode(U_ORIENTATION);
    R_CUBE.permutation = permutation_encode(R_PERMUTATION);
    R_CUBE.orientation = orientation_encode(R_ORIENTATION);
    F_CUBE.permutation = permutation_encode(F_PERMUTATION);
    F_CUBE.orientation = orientation_encode(F_ORIENTATION);

    init_permutation_move_table();
    init_orientation_move_table();
#ifdef PATTERN_DATABASE
    init_permutation_pattern_database();
    init_orientation_pattern_database();
#endif /* PATTERN_DATABASE */
}

void
cube_debug(Cube cube, FILE *stream)
{
    char permutation[7];
    char orientation[7];
    permutation_decode(cube.permutation, permutation);
    orientation_decode(cube.orientation, orientation);
    fprintf(stream, "Permutation: ");
    for (int i = 0; i < 7; i++) {
        fprintf(stream, "%s ", PERMUTATION_NAMES[(int)permutation[i]]);
    }
    fprintf(stream, "\nOrientation: ");
    for (int i = 0; i < 7; i++) {
        fprintf(stream, "%d ", orientation[i]);
    }
    fprintf(stream, "\n");
}

int
cube_equals(Cube lhs, Cube rhs)
{
    return lhs.permutation == rhs.permutation && lhs.orientation == rhs.orientation;
}

Cube
cube_multiply(Cube lhs, Cube rhs)
{
    char lhs_permutation[7];
    char lhs_orientation[7];
    char rhs_permutation[7];
    char rhs_orientation[7];
    char result_permutation[7];
    char result_orientation[7];
    char temp_orientation[7];

    // Decode permutation and orientation
    permutation_decode(lhs.permutation, lhs_permutation);
    orientation_decode(lhs.orientation, lhs_orientation);
    permutation_decode(rhs.permutation, rhs_permutation);
    orientation_decode(rhs.orientation, rhs_orientation);
    
    // Multiply the cubes
    permutation_multiply(lhs_permutation, rhs_permutation, result_permutation);
    permutation_multiply(lhs_permutation, rhs_orientation, temp_orientation);
    orientation_multiply(lhs_orientation, temp_orientation, result_orientation);

    // Encode the result and return it
    Cube result = {
        .permutation = permutation_encode(result_permutation),
        .orientation = orientation_encode(result_orientation)
    };
    return result;
}

Cube
cube_move(Cube lhs, int move)
{
    Cube result = {
        .permutation = PERMUTATION_TABLE[lhs.permutation * NUM_MOVES + move],
        .orientation = ORIENTATION_TABLE[lhs.orientation * NUM_MOVES + move]
    };
    return result;
}

int
cube_order(Cube cube)
{
    Cube current = cube;
    int order = 1;
    while (!cube_equals(current, IDENTITY_CUBE)) {
        current = cube_multiply(current, cube);
        order += 1;
    }
    return order;
}

Cube
cube_rand(void)
{
    // TODO: This is a bad implementation
    Cube cube;
    cube.permutation = (uint16_t)rand() % NUM_PERMUTATIONS;
    cube.orientation = (uint16_t)rand() % NUM_ORIENTATIONS;
    return cube;
}

#define MAX_SOLUTION_LENGTH 300

static uint8_t solution_buf[MAX_SOLUTION_LENGTH + 1];

static int
cube_solve_recursive(Cube cube, int depth, int max_depth)
{
#ifdef PATTERN_DATABASE
    char min_dist = MAX(
        PERMUTATION_PATTERN_DATABASE[cube.permutation],
        ORIENTATION_PATTERN_DATABASE[cube.orientation]
    );

    if (depth + min_dist > max_depth) {
        return 0;
    }
#endif /* PATTERN_DATABASE */

    if (depth == max_depth) {
        if (cube_equals(cube, IDENTITY_CUBE)) {
            solution_buf[depth] = SEQUENCE_END;
            return 1;
        } else {
            return 0;
        }
    }

    for (uint8_t move = 0; move < NUM_MOVES; move++) {
        Cube next_cube = cube_move(cube, move);
        solution_buf[depth] = move;
        if (cube_solve_recursive(next_cube, depth + 1, max_depth)) {
            return 1;
        }
    }

    return 0;
}

uint8_t *
cube_solve(Cube cube)
{
    int depth = 0;
    for (depth = 0; depth < MAX_SOLUTION_LENGTH; depth++) {
        if (cube_solve_recursive(cube, 0, depth)) {
            break;
        }
    }
    assert(depth < MAX_SOLUTION_LENGTH);
    return solution_buf;
}

#undef MAX_SOLUTION_LENGTH

Cube
cube_apply_sequence(Cube cube, uint8_t *sequence)
{
    for (int i = 0; sequence[i] != SEQUENCE_END; i++) {
        cube = cube_move(cube, sequence[i]);
    }
    return cube;
}

uint8_t
move_inverse(uint8_t move)
{
    uint8_t axis = move / 3;
    uint8_t turns = move % 3;
    uint8_t turns_inv = 2 - turns;
    return (uint8_t)(3 * axis) + turns_inv;
}

static char *MOVE_TO_STRING[NUM_MOVES] = {
    "U", "U2", "U'",
    "R", "R2", "R'",
    "F", "F2", "F'",
};
char *
move_to_string(uint8_t move)
{
    return MOVE_TO_STRING[(int)move];
}

int
sequence_equals(uint8_t *seq1, uint8_t *seq2)
{
    if (seq1 == seq2) {
        /* If both sequences point to the same memory we can return early */
        return 1;
    }
    int i = 0;
    while (1) {
        if (seq1[i] != seq2[i]) {
            return 0;
        } else if (seq1[i] == SEQUENCE_END) {
            return 1;
        }
        i++;
    }
}

#define MAX_INVERSE_LEN 511

static uint8_t inverse_buf[MAX_INVERSE_LEN + 1];

uint8_t *
sequence_inverse(uint8_t *sequence)
{
    if (sequence == NULL) {
        return NULL;
    }
    int len = sequence_length(sequence);
    if (len > MAX_INVERSE_LEN) {
        return NULL;
    }
    for (int i = 0; i < len; i++) {
        inverse_buf[i] = move_inverse(sequence[len - i - 1]);
    }
    inverse_buf[len] = SEQUENCE_END;
    return inverse_buf;
}

#undef MAX_INVERSE_LEN

int
sequence_length(uint8_t *sequence)
{
    if (sequence == NULL) {
        return -1;
    }
    for (int i = 0;; i++) {
        if (sequence[i] == SEQUENCE_END) {
            return i;
        }
    }
}

void
sequence_print(uint8_t *sequence, FILE *stream)
{
    if (sequence == NULL) {
        fputs("NULL", stream);
        return;
    } else if (sequence[0] == SEQUENCE_END) {
        return;
    }
    fprintf(stream, "%s", move_to_string(sequence[0]));
    for (int i = 1; sequence[i] != SEQUENCE_END; i++) {
        fprintf(stream, " %s", move_to_string(sequence[i]));
    }
}

void
permutation_multiply(char perm[7], char with[7], char result[7])
{
    for (int i = 0; i < 7; i++) {
        result[i] = with[(int)perm[i]];
    }
}

void
permutation_decode(uint16_t encoded, char decoded[7])
{
    for (char i = 0; i < 7; i++) {
        decoded[(int)i] = i;
    }
    for (int i = 1; i < 7; i++) {
        uint16_t rem = encoded % FACTORIAL[i + 1];
        encoded -= rem;
        int rot_right = rem / FACTORIAL[i];
        int rot_left = i + 1 - rot_right;
        for (int r = 0; r < rot_left; r++) {
            rotate_left(decoded, 6 - i, 7);
        }
    }
}

uint16_t
permutation_encode(char decoded[7])
{
    char decoded_copy[7];
    memcpy(decoded_copy, decoded, 7);
    uint16_t encoded = 0;
    for (int i = 0; i < 6; i++) {
        uint16_t rot = 0;
        while (decoded[i] != i) {
            rotate_left(decoded, i, 7);
            rot += 1;
        }
        encoded += (uint16_t)(rot * FACTORIAL[6 - i]);
    }
    return encoded;
}

void
orientation_multiply(char ori[7], char with[7], char result[7])
{
    for (int i = 0; i < 7; i++) {
        result[i] = (char)((ori[i] + with[i]) % 3);
    }
}

void
orientation_decode(uint16_t encoded, char decoded[7])
{
    int sum = 0;
    for (int i = 0; i < 6; i++) {
        decoded[i] = (char)(encoded % 3);
        sum += decoded[i];
        encoded /= 3;
    }
    decoded[6] = (char)(3 - sum % 3) % 3;
}

uint16_t
orientation_encode(char decoded[7])
{
    uint16_t encoded = 0;
    for (int i = 5; i >= 0; i--) {
        encoded = (uint16_t)(encoded * 3 + decoded[i]);
    }
    return encoded;
}

