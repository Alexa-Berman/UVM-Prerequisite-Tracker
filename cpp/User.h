//
// Created by Alexa Berman on 2/16/26.
//

#ifndef M1OP_ABERMAN6_USER_H
#define M1OP_ABERMAN6_USER_H

#include <string>
#include "Course.h"
#include "Subject.h"

using std::string;

// This class does not currently have much use, but will have use in later stages of the project
class User {
private:
    vector<Course> takenCourses;

    /* Standing:
     * Freshman: 1
     * Sophomore: 2
     * Junior: 3
     * Senior: 4
     */
    int standing;
    string uniqueId;

public:
    User(vector<Course> takenCourses);
    string setUniqueId();

    
    void addCourse(Course c);
    
    vector<Course> getTaken();

    int getStanding();
};


#endif //M1OP_ABERMAN6_USER_H