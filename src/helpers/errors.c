#include <stdio.h>

/* Show an error message for incorrect amount of args */
void bad_arg_count(unsigned int got, unsigned int expected) {
    printf("Insufficient arguments given\n");
    printf("Got %d, expected %d\n", got, expected);
}

/* Print error message with context for value which is too large */
void bad_length(const char* context, size_t got, size_t max) {
    printf("%s given is too long\n", context);
    printf("Got %zu bytes, max is %zu\n", got, max);
}

/* Print error message for a directory which does not exist */
void bad_dir(const char* dir) {
    printf("Directory %s does not exist\n", dir);
}
