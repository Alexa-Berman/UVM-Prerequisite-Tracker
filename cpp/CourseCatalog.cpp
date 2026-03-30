#include "CourseCatalog.h"

void CourseCatalog::add(Course* c) {
    courses[c->getCourseCode()] = c;
}

// Finds a course within the course catalog
Course* CourseCatalog::find(const string& code) const {
    auto it = courses.find(code);
    if (it != courses.end())
        return it->second;
    return nullptr;
}
