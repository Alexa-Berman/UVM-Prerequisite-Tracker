//
// Created by Alexa Berman on 1/23/26.
//

#include "Course.h"
#include "Subject.h"
#include "CourseCatalog.h"
#include <vector>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <optional>
#include <sstream>
#include "insertionSort.h"
#include <unordered_map>
#include <map>




// Constructor
Subject::Subject(string fileName, CourseCatalog& catalog)
    : subjectCode(fileName), catalog(catalog)
{
    getDataFromFile(fileName);
}

// Sets reqs for all courses
void Subject::resolveAllRequirements() {
    for (Course* c : courses) {
        parse_requirements(*c, c->getRawReqs());
    }
}

// Gets course information from the files
void Subject::getDataFromFile(string fileName) {
    string fName = "files/" + fileName + ".csv";
    ifstream fileIn(fName);
    if (!fileIn.is_open()) {
        cout << "FAILED TO OPEN FILE: " << fileName << endl;
        return;
    }

    string line;
    getline(fileIn, line); // discard header

    while (getline(fileIn, line)) {
        if (line.find_first_not_of(" \r\t\n") == string::npos)
            continue;

        string courseID, name, reqs, description;
        int credits = 0;

        stringstream ss(line);

        getline(ss, courseID, ',');

        if (ss.peek() == '"') {
            ss.get();
            getline(ss, name, '"');
            ss.get();
        } else {
            getline(ss, name, ',');
        }

        string creditStr;
        getline(ss, creditStr, ',');
        credits = stoi(creditStr);

        if (ss.peek() == '"') {
            ss.get();
            getline(ss, reqs, '"');
            ss.get();
        } else {
            getline(ss, reqs, ',');
        }

        if (ss.peek() == '"') {
            ss.get();
            getline(ss, description, '"');
        } else {
            getline(ss, description);
        }

        Course* c = new Course(*this, courseID, name, credits, reqs, description);
        courses.push_back(c);
        catalog.add(c);
    }
}

// Returns list of Courses for a given Subject
const vector<Course*>& Subject::getCourses() const {
    return courses;
}

// Returns the code for the Subject
const string& Subject::getCode() const {
    return subjectCode;
}

// Returns a subjct based on its name
const Course& Subject::findWithName(const string& cName) const {
    for (const Course* c : courses) {
        if (c->getName() == cName) {
            return *c;
        }
    }
    throw runtime_error("Course not found: " + cName);
}

// Goes through the string requirements and parses them into separate vecs
void Subject::parse_requirements(Course& course, string req) {
    vector<vector<string>> stringResult;
    vector<string> andParts;
    string current = "";
    int parenDepth = 0;

    // Split on | (top-level AND)
    for (char currChar : req) {
        if (currChar == '(')
            parenDepth++;
        if (currChar == ')')
            parenDepth--;

        if (currChar == '|' && parenDepth == 0) {
            andParts.push_back(current);
            current.clear();
        }
        else {
            current += currChar;
        }
    }
    if (!current.empty())
        andParts.push_back(current);

    // Split OR groups inside parentheses
    for (const string& part : andParts) {
        if (!part.empty() && part.front() == '(' && part.back() == ')') {
            vector<string> orGroup;
            string inner = part.substr(1, part.size() - 2);
            string token;

            for (char c : inner) {
                if (c == ',') {
                    if (!token.empty())
                        orGroup.push_back(token);
                    token.clear();
                }
                else {
                    token += c;
                }
            }
            if (!token.empty())
                orGroup.push_back(token);

            stringResult.push_back(orGroup);
        }
        else {
            stringResult.push_back({ part });
        }
    }

    vector<vector<string>> sPreReqs;
    vector<vector<string>> sCoReqs;
    vector<vector<string>> sPrevented;

    // Classify groups
    for (const vector<string>& part : stringResult) {
        if (part.empty())
            continue;

        char type = part[0][0];

        if (type == '!') {
            if (part.size() == 1) {
                string flag = part[0].substr(1);

                if (flag == "INS" || flag == "INSTRUCTOR") {
                    course.setPermission(true);
                    continue;
                }
                else if (flag == "SOP" || flag == "SOPHOMORE") {
                    course.setStanding("Sophomore");
                    continue;
                }
                else if (flag == "JUN" || flag == "JUNIOR") {
                    course.setStanding("Junior");
                    continue;
                }
                else if (flag == "SEN" || flag == "SENIOR") {
                    course.setStanding("Senior");
                    continue;
                }
            }
            sPreReqs.push_back(part);
        }
        else if (type == '?') {
            sCoReqs.push_back(part);
        }
        else if (type == '^') {
            sPrevented.push_back(part);
        }
        else if (type == '$') {
            course.addCatCore(part[0]);
        }
    }

    // Resolve Pre-reqs
    for (const vector<string> group : sPreReqs) {
        vector<Course*> temp;
        for (const string& s : group) {
            Course* found = catalog.find(s.substr(1));
            if (!found) {
                course.addStringReq(s);
            }
            else {
                temp.push_back(found);
            }
        }
        if (!temp.empty())
            course.addPreReqs(temp);
    }

    // Resolve Co-reqs
    for (const vector<string> group : sCoReqs) {
        vector<Course*> temp;
        for (const string& s : group) {
            Course* found = catalog.find(s.substr(1));
            if (!found) {
                course.addStringReq(s);
            }
            else {
                temp.push_back(found);
            }
        }
        if (!temp.empty())
            course.addCoReqs(temp);
    }

    // Resolve Prevented
    for (const vector<string> group : sPrevented) {
        vector<Course*> temp;
        for (const string& s : group) {
            Course* found = catalog.find(s.substr(1));
            if (!found) {
                course.addStringReq(s);
            }
            else {
                temp.push_back(found);
            }
        }
        if (!temp.empty())
            course.addPrevented(temp);
    }
}

// Outputs all reqs
void Subject::printReqs(ostream& out, Course& course) {
    // Pre-reqs
    if (course.getPreReqs().size() != 0) {
        cout << "Pre-Requisites:" << endl;
        for (const vector<Course*>& part : course.getPreReqs()) {
            if (part.empty()) {
                continue;
            }
            if (part.size() == 1) {
                cout << part[0]->getCourseCode() << " (" << part[0]->getName() << ") " << endl;
            }
            else {
                for (int i = 0; i < part.size() - 1; i++) {
                    cout << part[i]->getCourseCode() << " (" << part[i]->getName() << ") " << " or ";
                }
                cout << part.back()->getCourseCode() << " (" << part.back()->getName() << ") " << endl;
            }
        }
        cout << endl;
    }
    else {
        cout << "This class has no pre-requisites" << endl;
    }

    // Co-reqs
    if (course.getCoReqs().size() != 0) {
        cout << "Co-Requisites:" << endl;
        for (const vector<Course*>& part : course.getCoReqs()) {
            if (part.empty()) {
                continue;
            }
            if (part.size() == 1) {
                cout << part[0]->getCourseCode() << " (" << part[0]->getName() << ") " << endl;
            }
            else {
                for (int i = 0; i < part.size() - 1; i++) {
                    cout << part[i]->getCourseCode() << " (" << part[i]->getName() << ") " << " or ";
                }
                cout << part.back()->getCourseCode() << " (" << part.back()->getName() << ") " << endl;
            }
        }
        cout << endl;
    }
    else {
        cout << "This course has no co-requisites" << endl;
    }

    // Prevented
    if (course.getPrevented().size() != 0) {
        cout << "You cannot take this course after:" << endl;
        for (const vector<Course*>& part : course.getPrevented()) {
            if (part.empty()) continue;
            if (part.size() == 1) {
                cout << part[0]->getCourseCode() << " (" << part[0]->getName() << ") " << endl;
            }
            else {
                for (int i = 0; i < part.size() - 1; i++) {
                    cout << part[i]->getCourseCode() << " (" << part[i]->getName() << ") " << " or ";
                }
                cout << part.back()->getCourseCode() << " (" << part.back()->getName() << ") " << endl;
            }
        }
    }
}

void Subject::collectReqs(Course* course, vector<Course*>& visited, string& md) {
    for (const vector<Course*> group : course->getPreReqs()) {
        // OR group
        if (group.size() > 1) {
            for (int i = 0; i < group.size() - 1; i++) {
                md += group[i]->getCourseCode() + " --> " + course->getCourseCode() + "\n";
                md += group[i]->getCourseCode() + " -.- " + group[i+1]->getCourseCode() + "\n";
                md += group[i]->getCourseCode() + " ~~~ " + group[i+1]->getCourseCode() + "\n";

            }
            md += group[group.size()-1]->getCourseCode() + " --> " + course->getCourseCode() + "\n";

        }   
        // normal prereq
        else {
            Course* prereq = group[0];

            if(prereq->getCourseNum() != course->getCourseNum()){
                md += prereq->getCourseCode() + " --> " + course->getCourseCode() + "\n";

                if (find(visited.begin(), visited.end(), prereq) == visited.end()) {
                visited.push_back(prereq);
                collectReqs(prereq, visited, md);
                }
            } 
            else{
                md += prereq->getCourseCode() + " --- " + course->getCourseCode() + "\n";
                //md += prereq->getCourseCode() + " ~~~ " + course->getCourseCode() + "\n";
            }

        }
    }
}

string Subject::buildMermaid(Course* course){
    vector<Course*> visited;
    string md = "---\nconfig:\n    layout: dagre\n---\nflowchart TD\n";

    visited.push_back(course);
    cout << "Prereq groups: " << course->getPreReqs().size() << endl;

    collectReqs(course, visited, md);

    return md;
}

// Overloaded operator
ostream& operator<<(ostream& out, const Subject& sub) {
    for (const Course* c : sub.getCourses()) {
        out << *c;
    }
    return out;
}
