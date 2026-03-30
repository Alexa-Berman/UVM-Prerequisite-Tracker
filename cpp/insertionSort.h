#ifndef SORTING_INSERTIONSORT_H
#define SORTING_INSERTIONSORT_H

#include <vector>
#include "Course.h"

using std::vector;

vector<Course*> insertionSort(vector<Course*> vec) {
    int unsortedStartIndex, insertIndex;
    Course* toBeInserted;
    for (unsortedStartIndex = 1; unsortedStartIndex < vec.size(); ++unsortedStartIndex) {
        toBeInserted = vec[unsortedStartIndex];
        // Loop to shift over the larger elements
        insertIndex = unsortedStartIndex - 1;
        while (insertIndex >= 0 && vec[insertIndex]->getCourseNum() > toBeInserted->getCourseNum()) {
            vec[insertIndex + 1] = vec[insertIndex];
            --insertIndex;
        }
        // Put toBeInserted back into vec
        vec[insertIndex + 1] = toBeInserted;
    }
    return vec;
}

#endif
