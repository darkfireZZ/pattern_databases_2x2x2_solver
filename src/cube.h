
#ifndef CUBE_H
#define CUBE_H

#include <stdint.h>

#define NUM_PERMUTATIONS 5040
#define NUM_ORIENTATIONS 729

#define NUM_MOVES 9

// Move indices
#define U1 0
#define U2 1
#define U3 2
#define R1 3
#define R2 4
#define R3 5
#define F1 6
#define F2 7
#define F3 8

// Permutation indices
#define URF 0
#define ULF 1
#define ULB 2
#define URB 3
#define DRF 4
#define DLF 5
#define DRB 6

#define SEQUENCE_END NUM_MOVES

typedef struct Cube Cube;
struct Cube {
    uint16_t permutation;
    uint16_t orientation;
};

extern char IDENTITY_PERMUTATION[7];
extern char IDENTITY_ORIENTATION[7];

extern char U_PERMUTATION[7];
extern char U_ORIENTATION[7];
extern char R_PERMUTATION[7];
extern char R_ORIENTATION[7];
extern char F_PERMUTATION[7];
extern char F_ORIENTATION[7];

extern Cube IDENTITY_CUBE;
extern Cube U_CUBE;
extern Cube R_CUBE;
extern Cube F_CUBE;

void
cube_init(void);

void
cube_debug(Cube cube, FILE *stream);

int
cube_equals(Cube lhs, Cube rhs);

Cube
cube_multiply(Cube lhs, Cube rhs);

Cube
cube_move(Cube cube, int move);

int
cube_order(Cube cube);

Cube
cube_rand(void);

uint8_t *
cube_solve(Cube cube);

Cube
cube_apply_sequence(Cube cube, uint8_t *sequence);

uint8_t
move_inverse(uint8_t move);

char *
move_to_string(uint8_t move);

int
sequence_equals(uint8_t *seq1, uint8_t *seq2);

uint8_t *
sequence_inverse(uint8_t *sequence);

int
sequence_length(uint8_t *sequence);

void
sequence_print(uint8_t *sequence, FILE *stream);

void
permutation_multiply(char perm[7], char with[7], char result[7]);

void
permutation_decode(uint16_t encoded, char decoded[7]);

uint16_t
permutation_encode(char decoded[7]);

void
orientation_multiply(char ori[7], char with[7], char result[7]);

void
orientation_decode(uint16_t encoded, char decoded[7]);

uint16_t
orientation_encode(char decoded[7]);

#endif

