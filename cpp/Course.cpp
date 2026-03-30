//
// Created by Alexa Berman on 1/23/26.
//
#include "Course.h"
#include "Subject.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

// Regular constructor
Course::Course(Subject& subject, string courseCode, string name, int credits, string reqs, string desc) {
    this->courseCode = courseCode;
    this->name = name;
    this->credits = credits;
    this->rawReqs = reqs;

    instructorPermission = false;
    standing = "Freshman";

    this->desc = desc;
}

// Default constructor
Course::Course() {
    this->courseCode = "DEF1000";
    this->name = "Default";
    this->credits = 0;
    this->rawReqs = "";

    instructorPermission = false;
    standing = "Freshman";

    preReqs.clear();
    coReqs.clear();
    prevented.clear();
    catCore.clear();

    this->desc = "This is a default course";
}

// Getters
string Course::getCourseCode() const {
    return courseCode;
}

int Course::getCourseNum() const {
    int index = 0;
    bool flag = false;
    while (flag == false) {
        if (isdigit(courseCode[index])) {
            flag = true;
        }
        index++;
    }
    return stoi(courseCode.substr(index));
}

string Course::getName() const {
    return name;
}

int Course::getCredits() const {
    return credits;
}

const vector<vector<Course*>>& Course::getPreReqs() const {
    return preReqs;
}

const vector<vector<Course*>>& Course::getCoReqs() const {
    return coReqs;
}

const vector<vector<Course*>>& Course::getPrevented() const {
    return prevented;
}

string Course::getRawReqs() const {
    return rawReqs;
}

const vector<string>& Course::getStringReqs() const {
    return stringReqs;
}

vector<string> Course::getCatCore() const {
    return catCore;
}

string Course::getStanding() const {
    return standing;
}

bool Course::getPermission() const {
    return instructorPermission;
}

string Course::getDesc() const {
    return desc;
}

// Setters
void Course::addPreReqs(const vector<Course*>& pre) {
    preReqs.push_back(pre);
}

void Course::addCoReqs(const vector<Course*>& co) {
    coReqs.push_back(co);
}

void Course::addPrevented(const vector<Course*>& prev) {
    prevented.push_back(prev);
}

void Course::addStringReq(const string& req) {
    stringReqs.push_back(req);
}

void Course::addCatCore(string cat) {
    catCore.push_back(cat);
}

void Course::setStanding(string stand) {
    standing = stand;
}

void Course::setPermission(bool perm) {
    instructorPermission = perm;
}

bool Course::hasPreReqs(){
    if(this->getPreReqs().size() == 0){
        return false;
    }
    return true;
}

// Overloaded output operator
ostream& operator<<(ostream& out, const Course& course) {
    out << left
        << setw(9)  << course.getCourseCode()
        << setw(50) << course.getName()
        << setw(3)  << course.getCredits()
        << course.getDesc() << endl;
    return out;
}
