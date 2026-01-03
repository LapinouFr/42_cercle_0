#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include <string.h>
#include "../libft/libft.h"

int main(void) {

    printf("Tests pour ft_atoi:\n");

    char *atoi_tests[] = {
        "0",
        "42",
        "-42",
        "   42",
        "   -42",
        "+42",
        "-+42",
        "--42",
        "++42",
        "2147483647",      // INT_MAX
        "-2147483648",     // INT_MIN
        "9223372036854775807",   // LONG_MAX
        "-9223372036854775808",  // LONG_MIN
        "   +0",
        "   -0",
        "abc123",
        "123abc",
        "",
        " ",
        "\t\n\r\v\f 42",
        "  -0012a42",
        NULL
    };

    for (int i = 0; atoi_tests[i] != NULL; i++) {
        int expected = atoi(atoi_tests[i]);
        int result = ft_atoi(atoi_tests[i]);
        assert(expected == result);
        printf("[OK] Test %d : ft_atoi(\"%s\") = %d\n", i + 1, atoi_tests[i], result);
    }

    printf("\nTests pour ft_itoa:\n");

    int itoa_tests[] = {
        0,
        1,
        -1,
        42,
        -42,
        0x7FFFFFFF,     // INT_MAX
        0x80000000,    // INT_MIN
        123456789,
        -987654321,
        INT_MAX,
        INT_MIN
    };

    for (unsigned long i = 0; i < sizeof(itoa_tests)/sizeof(int); i++) {
        char *result = ft_itoa(itoa_tests[i]);
        char expected[12];
        sprintf(expected, "%d", itoa_tests[i]);
        assert(strcmp(result, expected) == 0);
        printf("[OK] Test %lu : ft_itoa(%d) = \"%s\"\n", i + 1, itoa_tests[i], result);
        free(result); 
    }

    printf("\nTous les tests ont été passés avec succès.\n");
    return 0;
}
