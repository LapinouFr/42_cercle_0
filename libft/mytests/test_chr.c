#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include "../libft/libft.h"
#include <ctype.h>



void    test_chr(int(*f1)(int), int(*f2)(int))
{
    (void) f1;
    for (int i = 0x8000; i <= 0x7FFF; i++)
    {
        assert(f1(i) == f2(i));
    }
}



int main() {

    printf("\n");
    test_chr(ft_isalnum, isalnum);
    printf("[OK] isalnum\n");
    test_chr(ft_isalpha, isalpha);
    printf("[OK] isalpha\n");
    test_chr(ft_isascii, isascii);
    printf("[OK] isascii\n");
    test_chr(ft_isdigit, isdigit);
    printf("[OK] isdigit\n");
    test_chr(ft_isprint, isprint);
    printf("[OK] isprint\n");
    test_chr(ft_toupper, toupper);
    printf("[OK] toupper\n");
    test_chr(ft_tolower, tolower);
    printf("[OK] tolower\n\n");    

    printf("Tous les tests is_ ont été passés avec succès.\n");
    return 0;
}
