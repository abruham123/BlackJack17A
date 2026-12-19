/* 
 * File:   MinMax.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Function templates for minimum and maximum.
 *          Same form as Assignment 6 CH16P3.
 */

#ifndef MINMAX_H
#define MINMAX_H

template <class T>
T minimum(T a, T b) {
    if (a < b) return a;
    return b;
}

template <class T>
T maximum(T a, T b) {
    if (a > b) return a;
    return b;
}

#endif /* MINMAX_H */
