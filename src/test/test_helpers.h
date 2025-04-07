
#ifndef TEST_HELPERS_H
#define TEST_HELPERS_H

#include <stdlib.h>
#include <stdio.h>

// Run a test and print a message if it fails.
#define TEST(test) \
    do { \
        printf("Running %s\n", #test); \
        if (!(test())) { \
            fputs("\033[1;31mTest failed: " #test "\033[0m\n", stderr); \
            return EXIT_FAILURE; \
        } \
    } while (0)

#define ASSERT(condition) \
    do { \
        if (!(condition)) { \
            fprintf(stderr, "\033[1;31m%s:%d: Assertion failed: " #condition "\n", __FILE__, __LINE__); \
            return 0; \
        } \
    } while (0)

#endif

