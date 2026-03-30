//
// Created by Alexa Berman on 2/16/26.
//

#include "User.h"
User::User(vector<Course> takenCourses){
    this->takenCourses = takenCourses;
    uniqueId = setUniqueId();
}

// !!!!!!This is currently a test output, make sure to change this!!!!!!!!!!!!
string User::setUniqueId(){
    return "test";
}

vector<Course> User::getTaken() {
    return takenCourses;
}
void User::addCourse(Course c){
    takenCourses.push_back(c);
}

int User::getStanding() {
    return standing;
}
