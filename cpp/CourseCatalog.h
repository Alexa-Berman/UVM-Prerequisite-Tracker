#ifndef COURSE_CATALOG_H
#define COURSE_CATALOG_H

#include <unordered_map>
#include <string>
#include "Course.h"
using std::unordered_map, std::string;

class CourseCatalog {
private:
    unordered_map<string, Course*> courses;

public:
    void add(Course* c);
    Course* find(const string& code) const;
};



#endif
