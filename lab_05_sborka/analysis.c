#include <stdio.h>
#include "lab_05.h"

int check_invariants(const StudentGrades *in, const GradesStats *res) {
    int test = 1;
    if (in->n != 0) {
        if (in->n > MAX_STUDENTS) {
            test = 0;
        }
        else {
            if ((size_t)res->passed_count + res->unpassed_count != in->n || (double)res->max_point < res->average) {
                test = 0;
            }
            for (size_t i = 0; i < in->n; i++) {
                if (in->points[i] < 0 || in->points[i] > 100 || res->max_point < in->points[i]) {
                    test = 0;
                }
            }
            for (size_t i = 0; i < res->max_count; i++) {
                if (res->max_indices[i] < 0 || (size_t)res->max_indices[i] >= in->n) {
                    test = 0;
                }
            }
            for (size_t i = 0; i < res->unpassed_count; i++) {
                if (res->unpassed_indices[i] < 0 || (size_t)res->unpassed_indices[i] >= in->n || res->unpassed_values[i] >= in->pass_point) {
                    test = 0;
                }
            }
        }
    }
    return test;
}

size_t analyze_grades_one_pass(const StudentGrades *in, GradesStats *res) {
    res->unpassed_count = 0;
    res->passed_count = 0;
    size_t one_pass = 0;
    if (in->n == 0) {
        return one_pass;
    }
    else {
        one_pass++;
        res->max_point = in->points[0];
        res->sum = in->points[0];
        res->max_count = 1;
        res->max_indices[0] = 0;
        if (in->points[0] >= in->pass_point) {
            res->passed_count = 1;
        } else {
            res->unpassed_values[0] = in->points[0];
            res->unpassed_indices[0] = 0;
            res->unpassed_count = 1;
        }
        for (size_t i = 1; i < in->n; i++) {
            res->sum += in->points[i];
            if (in->points[i] == res->max_point) {
                res->max_indices[res->max_count] = (int)i;
                (res->max_count)++;
            }
            else if (in->points[i] > res->max_point) {
                res->max_point = in->points[i];
                res->max_count = 1;
                res->max_indices[0] = (int)i;
            }
            if (in->points[i] >= in->pass_point) {
                (res->passed_count)++;
            }
            else {
                res->unpassed_values[res->unpassed_count] = in->points[i];
                res->unpassed_indices[res->unpassed_count] = (int)i;
                (res->unpassed_count)++;
            }
            one_pass++;
        }
        return one_pass;
    }
}

size_t analyze_grades_multi_pass(const StudentGrades *in, GradesStats *res) {
    size_t multi_pass = 0;
    if (in->n == 0) {
        return multi_pass;
    }
    else {
        multi_pass++;
        res->max_point = in->points[0];
        res->max_count = 1;
        res->max_indices[0] = 0;
        for (size_t i = 1; i < in->n; i++) {
            if (in->points[i] == res->max_point) {
                res->max_indices[res->max_count] = (int)i;
                (res->max_count)++;
            }
            else if (in->points[i] > res->max_point) {
                res->max_point = in->points[i];
                res->max_count = 1;
                res->max_indices[0] = (int)i;
            }
            multi_pass++;
        }
        multi_pass++;
        res->sum = in->points[0];
        for (size_t i = 1; i < in->n; i++) {
            res->sum += in->points[i];
            multi_pass++;
        }

        res->unpassed_count = 0;
        res->passed_count = 0;
        for (size_t i = 0; i < in->n; i++) {
            if (in->points[i] >= in->pass_point) {
                (res->passed_count)++;
            }
            else {
                res->unpassed_values[res->unpassed_count] = in->points[i];
                res->unpassed_indices[res->unpassed_count] = (int)i;
                (res->unpassed_count)++;
            }
            multi_pass++;
        }
        return multi_pass;
    }
}

