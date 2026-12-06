#include <stdio.h>
#include <stdlib.h>
#include "lab_05_addition.h"

int main(void)
{
    int m;
    int k;
    size_t n;
    int m_pos_rev[MAX] = {0};
    int k_pos_rev[MAX] = {0};
    int m_pos[MAX] = {0};
    int k_pos[MAX] = {0};
    int m_pos_sdvig[MAX] = {0};
    int k_pos_sdvig[MAX] = {0};
    int addition[MAX] = {0};
    int diff[MAX] = {0};

    size_t i = 0; // размер массива m
    size_t l = 0; // размер массива k

    m = read_valid_int("Введите целое число M (от -1000 до 1000): ");
    k = read_valid_int("Введите целое число K (от -1000 до 1000): ");

    printf("Сумма = %d, Разность = %d\n\n", (2 * m) + k, m - (k * 4));


    int m_fab = abs(m);
    int k_fab = abs(k);


    positive_massives(m_pos_rev, m_fab, &i);

    positive_massives(k_pos_rev, k_fab, &l);

    if (i > l) {
        massive_revers(i, &n, m_pos, m_pos_rev, k_pos, k_pos_rev);
    }
    else {
        massive_revers(l, &n, k_pos, k_pos_rev, m_pos, m_pos_rev);
    }

    if (m < 0) {
        negative_converter(m_pos, n);
    }
    if (k < 0) {
        negative_converter(k_pos, n);
    }

    print_binary("AM: ", m_pos, n);
    print_binary("AK: ", k_pos, n);

    size_t size_m_mult = n + 1;
    size_t size_k_mult = n + 2;



    for (size_t r = 0; r < n; r++)
    {

        k_pos_sdvig[r + 1] = k_pos[r];
        m_pos_sdvig[r + 2] = m_pos[r];
        if (k < 0) {
            k_pos_sdvig[0] = 1;
        }


        if (m < 0) {
            m_pos_sdvig[0] = 1;
            m_pos_sdvig[1] = 1;
        }
    }



    massive_addition(m_pos, k_pos_sdvig, size_m_mult, addition);
    negative_converter(k_pos, n);
    massive_addition(k_pos, m_pos_sdvig, size_k_mult, diff);
    int add = 0;
    int dif = 0;

    print_binary("10_2 * M + K:  ", addition, size_m_mult);
    print_binary("M - K * 100_2: ", diff, size_k_mult);

    if (addition[0] == 0) {
        binary_to_decimal(size_m_mult, addition, &add);
    }
    else {
        negative_converter(addition, size_m_mult);
        binary_to_decimal(size_m_mult, addition, &add);
        add = -add;
    }
    if (diff[0] == 0) {
        binary_to_decimal(size_k_mult, diff, &dif);
    }
    else {
        negative_converter(diff, size_k_mult);
        binary_to_decimal(size_k_mult, diff, &dif);
        dif = -dif;
    }

    printf("sum = %d dif = %d\n\n", add, dif);



    if (add == (2 * m) + k && dif == m - (k * 4)) {
        printf("PASS\n\n");
    }
    else {
        printf("FAIL\n\n");
    }
    return 0;
}

