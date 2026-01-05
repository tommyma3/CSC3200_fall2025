#include "student_math.h"


/** Constants */
const double PI = 3.14159265358979323846;
const double TWO_PI = 2 * PI;
const double HALF_PI = PI / 2;

/** Helper Function */
namespace {

    /** Takes an angle and takes it into the region (-PI, PI] */
    static double uniformAngle(double x) {
        if(x <= PI && x > -PI) {
            return x;
        } else if(x > PI) {
            return uniformAngle(x - TWO_PI);
        } else {
            return uniformAngle(x + TWO_PI);
        }
    }

    /** Check whether the angle is uniformed. */
    static bool isAngleUniformed(double x) {
        return (x <= PI && x > -PI);
    }

    /** Get a angle in degree and return that in radian. */
    static double degToRad(double x) {
        return x * PI / 180.0;
    }

    /** Factorial function */
    static double factorial(int n) {
        if(n < 0) return 0; // undefined
        if(n == 0 || n == 1) return 1;
        double result = 1;
        for(int i = 2; i <= n; ++i) {
            result *= i;
        }
        return result;
    }

    /** Exponential function */
    static double power(double base, int exp) {
        if(exp < 0) return 1 / power(base, -exp);
        if(exp == 0) return 1;
        double result = 1;
        for(int i = 0; i < exp; ++i) {
            result *= base;
        }
        return result;
    }
}

/** sin in radius */
double student_std::sin(double x) {

    /** Uniform the angle if not. */
    bool isUniformed = isAngleUniformed(x);
    if(!isUniformed) {
        x = uniformAngle(x);
    }

    /** Taylor expansion */
    double result = 0.0;
    for(int n = 0; n < 15; ++n) {
        double term = power(-1, n) * power(x, 2 * n + 1) / factorial(2 * n + 1);
        result += term;
    }

    return result;
}

/** cos in radius */
double student_std::cos(double x) {
    return student_std::sin(HALF_PI - x);
}

/** tan in radius */
double student_std::tan(double x) {
    return student_std::sin(x) / student_std::cos(x);
}

/** cot in radius */
double student_std::cot(double x) {
    return student_std::cos(x) / student_std::sin(x);
}


/** sin in degree */
double student_std::sin_deg(double x) {
    double rad = degToRad(x);
    return student_std::sin(rad);
}

/** cos in degree */
double student_std::cos_deg(double x) {
    double rad = degToRad(x);
    return student_std::cos(rad);
}

/** tan in degree */
double student_std::tan_deg(double x) {
    double rad = degToRad(x);
    return student_std::tan(rad);
}

/** cot in degree */
double student_std::cot_deg(double x) {
    double rad = degToRad(x);
    return student_std::cot(rad);
}

