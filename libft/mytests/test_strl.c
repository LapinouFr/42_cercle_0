#include "../libft/libft.h"
#include "unity/unity.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <bsd/string.h>

// Fonctions de configuration et de nettoyage pour Unity
void setUp(void) {}
void tearDown(void) {}



void test_ft_strlcpy_basic(void) {
    char src[] = "Hello, World!";
    char dest_ft[20];
    char dest_ref[20];
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcpy(dest_ft, src, size);
    size_t ret_ref = strlcpy(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcpy_zero_size(void) {
    char src[] = "Hello";
    char dest_ft[10] = "Initial";
    char dest_ref[10] = "Initial";
    size_t size = 0;

    size_t ret_ft = ft_strlcpy(dest_ft, src, size);
    size_t ret_ref = strlcpy(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcpy_empty_src(void) {
    char src[] = "";
    char dest_ft[10] = "Initial";
    char dest_ref[10] = "Initial";
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcpy(dest_ft, src, size);
    size_t ret_ref = strlcpy(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcpy_small_buffer(void) {
    char src[] = "Hello, World!";
    char dest_ft[5];
    char dest_ref[5];
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcpy(dest_ft, src, size);
    size_t ret_ref = strlcpy(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

// Test pour les pointeurs NULL en tant que source
void test_ft_strlcpy_null_src(void) {
 /*   char dest_ft[10] = "Initial";
    char dest_ref[10] = "Initial";
    size_t size = sizeof(dest_ft);

    // Attendre un comportement défini si la source est NULL
    size_t ret_ft = ft_strlcpy(dest_ft, NULL, size);
    size_t ret_ref = strlcpy(dest_ref, NULL, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);*/
}

// Test pour les pointeurs NULL en tant que destination
void test_ft_strlcpy_null_dest(void) {
   /* char src[] = "Hello";
    size_t size = 10;

    // Attendre un comportement défini si la destination est NULL
    size_t ret_ft = ft_strlcpy(NULL, src, size);
    size_t ret_ref = strlcpy(NULL, src, size);

    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);*/
}

// Test avec des tailles très grandes pour détecter des problèmes d'entiers
void test_ft_strlcpy_large_size(void) {
    char src[] = "Hello";
    char dest_ft[10];
    char dest_ref[10];
    size_t size = SIZE_MAX; // Taille maximale possible

    size_t ret_ft = ft_strlcpy(dest_ft, src, size);
    size_t ret_ref = strlcpy(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

// Test avec des régions de mémoire qui se chevauchent
void test_ft_strlcpy_overlapping(void) {
    char buffer_ft[20] = "Hello, World!";
	char buffer_ref[20] = "Hello, World!";
    size_t size = sizeof(buffer_ft);

    size_t ret_ft = sizeof(buffer_ft) - 1;
	ft_strlcpy(buffer_ft + 7, buffer_ft, size - 7);
    size_t ret_ref = strlcpy(buffer_ref + 7, buffer_ref, size - 7);

    TEST_ASSERT_EQUAL_STRING(buffer_ref + 7, buffer_ft + 7);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

// Test avec des chaînes contenant des caractères nuls
void test_ft_strlcpy_embedded_nulls(void) {
    /*char src[] = "Hello\0World";
    char dest_ft[20];
    char dest_ref[20];
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcpy(dest_ft, src, size);
    size_t ret_ref = strlcpy(dest_ref, src, size);
	printf("|%s|\n", dest_ref);
	printf("|%s|\n", dest_ft);
    TEST_ASSERT_EQUAL_MEMORY(dest_ref, dest_ft, size);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);*/
}

// ======================================= Fonctions de test pour ft_strlcat ========================================================

void test_ft_strlcat_basic(void) {
    char src[] = "World!";
    char dest_ft[20] = "Hello, ";
    char dest_ref[20] = "Hello, ";
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcat(dest_ft, src, size);
    size_t ret_ref = strlcat(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_zero_size(void) {
    char src[] = "World!";
    char dest_ft[20] = "Hello, ";
    char dest_ref[20] = "Hello, ";
    size_t size = 0;

    size_t ret_ft = ft_strlcat(dest_ft, src, size);
    size_t ret_ref = strlcat(dest_ref, src, size);

    // Le contenu de dest_ft n'est pas modifié
    TEST_ASSERT_EQUAL_STRING_LEN(dest_ref, dest_ft, 0);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_empty_src(void) {
    char src[] = "";
    char dest_ft[20] = "Hello, ";
    char dest_ref[20] = "Hello, ";
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcat(dest_ft, src, size);
    size_t ret_ref = strlcat(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_empty_dest(void) {
    char src[] = "Hello, World!";
    char dest_ft[20] = "";
    char dest_ref[20] = "";
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcat(dest_ft, src, size);
    size_t ret_ref = strlcat(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_dest_no_null_termination(void) {
    char src[] = "World!";
    char dest_ft[20] = {'H', 'e', 'l', 'l', 'o', ',', ' '}; // Pas de '\0' à la fin
    char dest_ref[20] = {'H', 'e', 'l', 'l', 'o', ',', ' '};
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcat(dest_ft, src, size);
    size_t ret_ref = strlcat(dest_ref, src, size);

    TEST_ASSERT_EQUAL_MEMORY(dest_ref, dest_ft, sizeof(dest_ft));
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_small_buffer(void) {
    char src[] = "World!";
    char dest_ft[10] = "Hello, ";
    char dest_ref[10] = "Hello, ";
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcat(dest_ft, src, size);
    size_t ret_ref = strlcat(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_null_src(void) {
    //char dest_ft[20] = "Hello, ";
    //char dest_ref[20] = "Hello, ";
    //size_t size = sizeof(dest_ft);

    //size_t ret_ft = ft_strlcat(dest_ft, NULL, size);
    //size_t ret_ref = strlcat(dest_ref, NULL, size);

    //TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    //TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_null_dest(void) {
    ///char src[] = "World!";
    //size_t size = 10;

    //size_t ret_ft = ft_strlcat(NULL, src, size);
    //size_t ret_ref = strlcat(NULL, src, size);

    //TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_overlapping(void) {
    /*char buffer[30] = "Hello, ";
    size_t size = sizeof(buffer);

    size_t ret_ft = size - 1;
	ft_strlcat(buffer, buffer + 2, size);
    size_t ret_ref = strlcat(buffer, buffer + 2, size);

    TEST_ASSERT_EQUAL_STRING(buffer, buffer);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);*/
}

void test_ft_strlcat_large_size(void) {
    char src[] = "World!";
    char dest_ft[20] = "Hello, ";
    char dest_ref[20] = "Hello, ";
    size_t size = SIZE_MAX;

    size_t ret_ft = ft_strlcat(dest_ft, src, size);
    size_t ret_ref = strlcat(dest_ref, src, size);

    TEST_ASSERT_EQUAL_STRING(dest_ref, dest_ft);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}

void test_ft_strlcat_embedded_nulls(void) {
    char src[] = "World\0!";
    char dest_ft[20] = "Hello, ";
    char dest_ref[20] = "Hello, ";
    size_t size = sizeof(dest_ft);

    size_t ret_ft = ft_strlcat(dest_ft, src, size);
    size_t ret_ref = strlcat(dest_ref, src, size);

    TEST_ASSERT_EQUAL_MEMORY(dest_ref, dest_ft, size);
    TEST_ASSERT_EQUAL_UINT(ret_ref, ret_ft);
}


// Fonction principale de test

int main(void) {
    UNITY_BEGIN();

    // Tests pour ft_strlcpy
    RUN_TEST(test_ft_strlcpy_basic);
    RUN_TEST(test_ft_strlcpy_zero_size);
    RUN_TEST(test_ft_strlcpy_empty_src);
    RUN_TEST(test_ft_strlcpy_small_buffer);
    RUN_TEST(test_ft_strlcpy_null_src);
    RUN_TEST(test_ft_strlcpy_null_dest);
    RUN_TEST(test_ft_strlcpy_large_size);
    RUN_TEST(test_ft_strlcpy_overlapping);
    RUN_TEST(test_ft_strlcpy_embedded_nulls);

    // Tests pour ft_strlcat
    RUN_TEST(test_ft_strlcat_basic);
    RUN_TEST(test_ft_strlcat_zero_size);
    RUN_TEST(test_ft_strlcat_empty_src);
    RUN_TEST(test_ft_strlcat_empty_dest);
    RUN_TEST(test_ft_strlcat_dest_no_null_termination);
    RUN_TEST(test_ft_strlcat_small_buffer);
    RUN_TEST(test_ft_strlcat_null_src);
    RUN_TEST(test_ft_strlcat_null_dest);
    RUN_TEST(test_ft_strlcat_overlapping);
    RUN_TEST(test_ft_strlcat_large_size);
    RUN_TEST(test_ft_strlcat_embedded_nulls);

    return UNITY_END();
}
