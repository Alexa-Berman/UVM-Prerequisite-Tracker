//
// Created by Alexa Berman on 1/23/26.
//

#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include <iostream>

using std::string;
using std::vector;
using std::ostream;
using std::isdigit;

class Subject;

class Course {
private:
    string courseCode;
    string name;
    int credits;
    string rawReqs;

    vector<vector<Course*>> preReqs;
    vector<vector<Course*>> coReqs;
    vector<vector<Course*>> prevented;


    vector<string> stringReqs;
    vector<string> catCore;

    string standing;
    bool instructorPermission;
    string desc;

public:
    Course(Subject& subject, string courseCode, string name, int credits, string reqs, string desc);
    Course();

    // Getters
    string getCourseCode() const;
    int getCourseNum() const;
    string getName() const;
    int getCredits() const;
    const vector<vector<Course*>>& getPreReqs() const;
    const vector<vector<Course*>>& getCoReqs() const;
    const vector<vector<Course*>>& getPrevented() const;
    const vector<string>& getStringReqs() const;
    string getRawReqs() const;
    vector<string> getCatCore() const;
    string getStanding() const;
    bool getPermission() const;
    string getDesc() const;

    // Setters
    void addPreReqs(const vector<Course*>& pre);
    void addCoReqs(const vector<Course*>& co);
    void addPrevented(const vector<Course*>& prev);
    void addStringReq(const string& req);
    void addCatCore(string cat);
    void setStanding(string stand);
    void setPermission(bool perm);

    bool hasPreReqs();


    // Overloaded output operator
    friend ostream& operator<<(ostream& out, const Course& course);
};

#endif
