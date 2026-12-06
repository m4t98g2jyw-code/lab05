#ifndef LAB_05_H
#define LAB_05_H

#define MAX_STUDENTS 100
#define EPSILON 1e-13

typedef struct {
int points[MAX_STUDENTS];  
size_t n;
int pass_point;          
} StudentGrades;

typedef struct {
    int sum;
    double average;
    int max_point;
    int max_indices[MAX_STUDENTS];
    size_t max_count;
    int passed_count;
    int unpassed_values[MAX_STUDENTS];
    int unpassed_indices[MAX_STUDENTS];
    size_t unpassed_count;
} GradesStats;


typedef struct {
    int insert_point;
    int insert_point_index;
    int delete_point_index;
} Insert_delete_ops;



int read_valid_int(const char *prompt, double min, double max);
void input_data(StudentGrades *in);
void print_grades(const StudentGrades *in);
void analyze_grades(const StudentGrades *in, GradesStats *res);
void print_stats(const StudentGrades *in, const GradesStats *res);
int insert_grade(StudentGrades *in, const Insert_delete_ops *dop);
int delete_grade(StudentGrades *in, const Insert_delete_ops *dop);
int check_invariants(const StudentGrades *in, const GradesStats *res);
size_t analyze_grades_one_pass(const StudentGrades *in, GradesStats *res);
size_t analyze_grades_multi_pass(const StudentGrades *in, GradesStats *res);
void run_visits_experiment(const StudentGrades *in, GradesStats *res);
void test_choose(void);
void insert_delete_test_choose(void);
void main_one_time_performance(void);
#endif
