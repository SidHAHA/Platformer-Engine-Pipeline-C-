# ifndef MATH_H
# define MATH_H

inline float absolute(float x)
{
    return x > 0 ? x : -x;
}

inline int sign(float x)
{
    if(x > 0) return 1;
    else if(x < 0) return -1;
    else return 0;
}

# endif