#include <emscripten.h>
#include <string>
#include <vector>
#include <sstream>
#include "CourseCatalog.h"
#include "Subject.h"

static CourseCatalog catalog;
static vector<Subject> subjects;
static bool initialized = false;

void initialize()
{
    if (initialized)
        return;

    vector<string> subjectCodes = {
        "ALE", "ANPS", "ANTH", "ARTH", "ARTS", "ASCI",
        "ASL", "ASTR", "BCOR", "BHSC", "BIOC", "BIOL",
        "BME", "BUS", "CALS", "CAS", "CDAE", "CEE", "CEMS",
        "CHEM", "CHIN", "CIS", "CLAS", "CMPE", "CNSL",
        "COMU", "CRES", "CS", "CSD", "DNCE", "ECLD", "ECON",
        "ECSP", "EDEC", "EDEL", "EDFS", "EDHI", "EDLP", "EDML",
        "EDPE", "EDSC", "EDSP", "EDTE", "EE", "EMED", "EMGT", "ENGL",
        "ENGR", "ENSC", "ENVS", "EXSC", "FOR", "FREN", "FS", "FTS",
        "GEOG", "GEOL", "GERM", "GRK", "GRS", "GSWS", "HCOL",
        "HDF", "HEBR", "HLTH", "HP", "HSCI", "HSOC", "HST", "HUMN",
        "ITAL", "JAPN", "JS", "LAT", "LING", "MATH", "ME", "MLS", "MMG",
        "MRAD", "MS", "MU", "MUE", "MUL", "NFS", "NH", "NR", "NSCI",
        "PA", "PBIO", "PEAC", "PH", "PHIL", "PHYS", "POLS", "PRNU", "PRT",
        "PSYS", "RADT", "REL", "RUSS", "SEP", "SOA", "SOC",
        "SPAN", "SPCH", "STAT", "SWSS", "THE", "VS", "WFB", "WLIT"};

    for (const string &code : subjectCodes){
        subjects.emplace_back(code, catalog);
    }

    for (Subject &s : subjects){
        s.resolveAllRequirements();
    }

    initialized = true;
}

// In part written by AI. Emscripten is poorly documented for C++, so figuring out how to convert the functions to some
// thing callable in js was hard
extern "C"
{

    EMSCRIPTEN_KEEPALIVE

    const char *buildMermaid(const char *courseCode)
    {
        static string result;
        initialize(); 

        Course *course = catalog.find(courseCode);

        if (!course)
        {
            result = "graph TD\n";
            return result.c_str();
        }

        // use your existing function
        for (Subject &s : subjects)
        {
            for (Course *c : s.getCourses())
            {
                if (c == course)
                {
                    result = s.buildMermaid(course);
                    return result.c_str();
                }
            }
        }

        result = "graph TD\n";
        return result.c_str();
    }
    
    const char* getCourseInfo(const char* cCode) {
        initialize();
        static string result;

        Course* c = catalog.find(cCode);

        if (!c) {
            result = "{}";
            return result.c_str();
        }

        // Build JSON safely
        result = "{";

        result += "\"name\":\"" + c->getName() + "\",";
        result += "\"code\":\"" + c->getCourseCode() + "\",";
        result += "\"credits\":" + to_string(c->getCredits()) + ",";

        // catCore array
        result += "\"catCore\":[";
        const auto& cores = c->getCatCore();
        for (size_t i = 0; i < cores.size(); i++) {
            result += "\"" + cores[i] + "\"";
            if (i < cores.size() - 1) result += ",";
        }
        result += "],";

        result += "\"description\":\"" + c->getDesc() + "\"";

        result += "}";

        return result.c_str();
    }
}