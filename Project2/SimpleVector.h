/* 
 * File:   SimpleVector.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Class template adapted from the course SimpleVector.
 *          Holds any type that has a default constructor, including
 *          PlayerRecord. Bad subscripts throw instead of exiting.
 */

#ifndef SIMPLEVECTOR_H
#define SIMPLEVECTOR_H

#include <iostream>
#include <new>
#include <string>
using namespace std;

template <class T>
class SimpleVector {
    private:
        T *aptr;
        int arraySize;
        void memError();
        void subError();

    public:
        class BadIndex {
            public:
                string what() const { return "SimpleVector subscript out of range."; }
        };

        SimpleVector() { aptr = 0; arraySize = 0; }
        SimpleVector(int s);
        SimpleVector(const SimpleVector &obj);
        ~SimpleVector();
        int size() const { return arraySize; }
        T getElementAt(int position);
        T &operator[](const int &sub);
};

template <class T>
void SimpleVector<T>::memError() {
    cout << "ERROR: Cannot allocate memory.\n";
}

template <class T>
void SimpleVector<T>::subError() {
    throw BadIndex();
}

template <class T>
SimpleVector<T>::SimpleVector(int s) {
    arraySize = (s >= 0) ? s : 0;
    aptr = 0;
    if (arraySize > 0) {
        try {
            aptr = new T[arraySize];
        } catch (bad_alloc) {
            memError();
            arraySize = 0;
            aptr = 0;
        }
    }
}

template <class T>
SimpleVector<T>::SimpleVector(const SimpleVector &obj) {
    arraySize = obj.arraySize;
    aptr = 0;
    if (arraySize > 0) {
        aptr = new T[arraySize];
        for (int count = 0; count < arraySize; count++) {
            *(aptr + count) = *(obj.aptr + count);
        }
    }
}

template <class T>
SimpleVector<T>::~SimpleVector() {
    if (arraySize > 0) delete [] aptr;
}

template <class T>
T SimpleVector<T>::getElementAt(int sub) {
    if (sub < 0 || sub >= arraySize) subError();
    return aptr[sub];
}

template <class T>
T &SimpleVector<T>::operator[](const int &sub) {
    if (sub < 0 || sub >= arraySize) subError();
    return aptr[sub];
}

#endif /* SIMPLEVECTOR_H */
