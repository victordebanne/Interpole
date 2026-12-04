#include <stdlib.h>
#include <math.h>

#include "string_util.h"
#include "vector.h"
#include "my_math.h"
#include "algo.h"


struct Vector linear_interp(double a, double b, int steps){
    if( a <= 0 || b <= 0) return NULL_Vector();
    double A = (b - a) / (steps + 1);
    double B = a;
    struct Vector v;
    init_Vector(&v, steps + 2);
    for(int i = 0; i < steps + 1; i++){
        v.values[i] = A * i + B;
    }
    v.values[steps + 1] = b;
    return v;
}   

struct Vector exp_interp(double a, double b, int steps, double k){
    if( a <= 0 || b <= 0 || k < 0 || k >= 1) return NULL_Vector();
    int I = 1;
    if(a > b) I = -1;
    double A = a * (I * (k - 1) + 1);
    double B = I * (a * (1 - k));
    double C = 1 + fabs(b - a)/ (a * (1 - k));
    struct Vector v;
    init_Vector(&v, steps + 2);
    for(int i = 0; i < steps + 1; i++){
        v.values[i] = A + B * pow(C,  (i * 1.0) / (steps + 1.0));
    }
    v.values[steps + 1] = b;
    return v;
}

double h(double x, double p_1, double p_2, int n, double k){
    return k * p_1 + p_1 * (1 - k) * pow((p_2 - k * p_1) / (p_1 * (1 - k)), x / n);
}

double i(double x, double p_1, double p_2, int n, double k){
    k = 2 - k;
    return k * p_1 + p_1 * (1 - k) * pow((k * p_1 - p_2) / (p_1 * (k - 1)), x / n);
}

double j(double x, double p_1, double p_2, int n, double k){
    return k * p_2 + (p_1 - k * p_2) * pow((p_1 - k * p_2) / (p_2 * (1 - k)), -x / n);
}

double l(double x, double p_1, double p_2, int n, double k){
    k = 2 - k;
    return k * p_2 + (p_1 - k * p_2) * pow((k * p_2 - p_1) / (p_2 * (k - 1)), -x / n);
}

double F_1(double x, double p_1, double p_2, int n, double k){
    if (p_1 < p_2) return h(x, p_1, p_2, n, k);
    else return i(x, p_1, p_2, n, k);
}

double F_2(double x, double p_1, double p_2, int n, double k){
    if (p_1 < p_2) return h(x, p_1, p_2, n, k);
    else return j(x, p_1, p_2, n, k);
}

double F_3(double x, double p_1, double p_2, int n, double k){
    if (p_1 < p_2) return l(x, p_1, p_2, n, k);
    else return i(x, p_1, p_2, n, k);
}

double F_4(double x, double p_1, double p_2, int n, double k){
    if (p_1 < p_2) return l(x, p_1, p_2, n, k);
    else return j(x, p_1, p_2, n, k);
}

struct Vector exp_interp_families(double a, double b, int steps, double k, char *function){
    if( a <= 0 || b <= 0 || k < 0 || k >= 1) return NULL_Vector();
    struct Vector v;
    init_Vector(&v, steps + 2);
    for(int i = 0; i < steps + 1; i++){
        if(string_compare(function, "exp1"))v.values[i] = F_1(i, a, b, steps + 1, k);
        else if(string_compare(function, "exp2"))v.values[i] = F_2(i, a, b, steps + 1, k);
        else if(string_compare(function, "exp3"))v.values[i] = F_3(i, a, b, steps + 1, k);
        else if(string_compare(function, "exp4"))v.values[i] = F_4(i, a, b, steps + 1, k);
    }
    v.values[steps + 1] = b;
    return v;
}

struct Vector interp(double a, double b, int steps, char *function, double k){
    if(string_compare(function, "linear")){
        return linear_interp(a, b, steps);
    }
    else if(string_compare(function, "exp")){
        return exp_interp(a, b, steps, k);
    }
    else if(
        string_compare(function, "exp1") || 
        string_compare(function, "exp2") ||
        string_compare(function, "exp3") ||
        string_compare(function, "exp4")
        ){
        return exp_interp_families(a, b, steps, k, function);
    }
    else return NULL_Vector();
}

struct Vector *chord_interp(struct Vector *u, struct Vector *v, int steps, char *function, double k){
    if(u->len != v->len){
        return NULL;
    }
    struct Vector *m = malloc(u->len * sizeof(struct Vector));
    for(int i = 0; i < u->len; i++){
        m[i] = interp(u->values[i], v->values[i], steps, function, k);
    }
    return m;
}
