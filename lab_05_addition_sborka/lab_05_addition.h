#ifndef LAB_05_ADDITION_H
#define LAB_05_ADDITION_H

#define MAX 1000
#define MIN -1000
#define EPSILON 1e-13

int read_valid_int(const char *prompt);
void positive_massives(int pos_rev[], int number, size_t *number_size);
void massive_revers(size_t bigger_size_numb, size_t *n, int bigger_size_numb_pos[], int bigger_size_numb_pos_rev[], int smaller_size_numb_pos[], int smaller_size_numb_pos_rev[]);
void negative_converter(int pos[], size_t n);
void massive_addition(int slag_1[], int slag_2[], size_t addition_length, int sum[]);
void print_binary(const char *label, const int arr[], size_t len);
void binary_to_decimal(size_t n, const int arr[], int *sum);
#endif
