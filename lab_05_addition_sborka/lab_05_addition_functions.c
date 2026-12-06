#include <stdio.h>
#include <math.h>
#include "lab_05_addition.h"


int read_valid_int(const char *prompt) {
    printf("%s", prompt);
    double value;

    int is_valid = scanf("%lf", &value);
    while (getchar() != '\n');
    while (is_valid != 1 || value - floor(value) > EPSILON || value < MIN || value > MAX || isfinite(value) != 1) {
        printf("Данные невалидны. Введите заново: ");
        is_valid = scanf("%lf", &value);
        while (getchar() != '\n');
    }
    return (int)value;
}




void positive_massives(int pos_rev[], int number, size_t *number_size)
{
    if (number == 0)
    {
        pos_rev[0] = 0;
        (*number_size)++;
    }
    else
    {
        while (number != 0)
        {
            pos_rev[*number_size] = (number % 2);
            number = (number / 2);
            (*number_size)++;
        }
    }
}

void massive_revers(size_t bigger_size_numb, size_t *n, int bigger_size_numb_pos[], int bigger_size_numb_pos_rev[], int smaller_size_numb_pos[], int smaller_size_numb_pos_rev[]) {
        for (size_t j = 0; j < bigger_size_numb; j++)
        {
            bigger_size_numb_pos[j+4] = bigger_size_numb_pos_rev[(bigger_size_numb - 1) - j];
        }
        for (size_t j = 0; j < bigger_size_numb; j++)
        {
            smaller_size_numb_pos[j+4] = smaller_size_numb_pos_rev[(bigger_size_numb - 1) - j];
        }
        *n = bigger_size_numb+4;
}

void negative_converter(int pos[], size_t n) {
    int odin[MAX] = {0};
    for (size_t i = 0; i < n; i++) {
        if (pos[i] == 0) {
            pos[i] = 1;
        }
        else {
            pos[i] = 0;
        }
    }
    odin[n-1] = 1;
    int step_nak = 0;
    for (int i =  (int)n - 1; i >= 0; i--) {
        switch (pos[i] +  odin[i] + step_nak) {
        case 0:
            pos[i] = 0;
            step_nak = 0;
            break;
        case 1:
            pos[i] = 1;
            step_nak = 0;
            break;
        case 2:
            pos[i] = 0;
            step_nak = 1;
            break;
        case 3:
            pos[i] = 1;
            step_nak = 1;
            break;
        }
    }
}


void massive_addition(int slag_1[], int slag_2[], size_t addition_length, int sum[])
{
    int step_nak = 0;
    for (int i =  (int)addition_length - 1; i >= 0; i--) {
        switch (slag_1[i] +  slag_2[i] + step_nak) {
        case 0:
            sum[i] = 0;
            step_nak = 0;
            break;
        case 1:
            sum[i] = 1;
            step_nak = 0;
            break;
        case 2:
            sum[i] = 0;
            step_nak = 1;
            break;
        case 3:
            sum[i] = 1;
            step_nak = 1;
            break;
        }
    }
}

void print_binary(const char *label, const int arr[], size_t len) {
    printf("%s", label);
    for (size_t i = 0; i < len; i++) {
        printf("%d", arr[i]);
    }
    printf("\n");
}


void binary_to_decimal(size_t n, const int arr[], int *sum) {
    int power = 1;
    for (int i = (int)n - 1; i >= 0; i--) {
        if (arr[i] == 1) {
            *sum += power;
        }
    power *= 2;
    }
}

