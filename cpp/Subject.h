#include <vector>
//
// Created by Alexa Berman on 1/23/26.
//

#ifndef M1OP_ABERMAN6_SUBJECT_H
#define M1OP_ABERMAN6_SUBJECT_H
#include <vector>
#include "Course.h"
#include "CourseCatalog.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <optional>
#include <set>
#include <unordered_map>
using namespace std;


class Subject {
private:
    string subjectCode;
    vector<Course*> courses;
    CourseCatalog& catalog;

public:
    Subject(string fileName, CourseCatalog& catalog);
    void resolveAllRequirements();

    // Returns the subject code, i.e "ALE"
    const string& getCode() const;
    // Returns the entire vector of Course objects
    const vector<Course*>& getCourses() const;

    void getDataFromFile(string fileName);
    void parse_requirements(Course& course, string req);
    void printReqs(ostream& out, Course& course);

    const Course& findWithName(const string& cName) const;

    // Find all the pre-requisites for a course
    void collectReqs(Course* course, vector<Course*>& visited, string& md);
    string buildMermaid(Course* course);


    // Overloaded output operator
    friend ostream& operator<<(ostream& out, const Subject& sub);
};

#endif //M1OP_ABERMAN6_SUBJECT_H