/* 
 * File:   Prob2Sort.h
 * Author: Abraham Murillo
 * Date:   December 18, 2026
 * Purpose: Prob2Sort class template
 *          Sorts a 1-D array, or the rows of a 2-D array stored as 1-D,
 *          by rearranging an index instead of the original values.
 *          The template lives in this header, the same way MinMax.h does.
 */

#ifndef PROB2SORT_H
#define PROB2SORT_H

//This class sorts arrays either ascending or descending
template<class T>
class Prob2Sort {
    private:
        int *index;   // Index that is utilized in the sort

    public:
        Prob2Sort() { index = nullptr; }          // Constructor
        ~Prob2Sort() { delete [] index; }         // Destructor

        T *sortArray(const T *, int, bool);                 // Sorts a single column array
        T *sortArray(const T *, int, int, int, bool);       // Sorts a 2 dimensional array
                                                            // represented as a 1 dim array
};

// sortArray - sort one column of values and return a new array.
// The caller's array stays unchanged. index holds the sorted positions.
template<class T>
T *Prob2Sort<T>::sortArray(const T *array, int size, bool ascending) {
    delete [] index;              // a second call must not leak the old index
    index = new int[size];
    for (int i = 0; i < size; i++)
        index[i] = i;

    // Mark sort: compare through the index, swap only the index values
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            bool outOfOrder = ascending ? array[index[i]] > array[index[j]]
                                        : array[index[i]] < array[index[j]];
            if (outOfOrder) {
                int temp = index[i];
                index[i] = index[j];
                index[j] = temp;
            }
        }
    }

    T *sorted = new T[size];
    for (int i = 0; i < size; i++)
        sorted[i] = array[index[i]];
    return sorted;
}

// sortArray - sort rows by one column. column is 1-based, so column 15
// is the last letter of each 16-character row (the 16th character is '\n').
template<class T>
T *Prob2Sort<T>::sortArray(const T *array, int rows, int cols, int column, bool ascending) {
    int col = column - 1;                 // driver column 15 -> index 14
    if (col < 0) col = 0;
    if (col >= cols) col = cols - 1;

    delete [] index;
    index = new int[rows];
    for (int i = 0; i < rows; i++)
        index[i] = i;

    // Compare the chosen column, then move whole rows by swapping indices
    for (int i = 0; i < rows; i++) {
        for (int j = i + 1; j < rows; j++) {
            T left  = array[index[i] * cols + col];
            T right = array[index[j] * cols + col];
            bool outOfOrder = ascending ? left > right : left < right;
            if (outOfOrder) {
                int temp = index[i];
                index[i] = index[j];
                index[j] = temp;
            }
        }
    }

    T *sorted = new T[rows * cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            sorted[i * cols + j] = array[index[i] * cols + j];
    }
    return sorted;
}

#endif /* PROB2SORT_H */
