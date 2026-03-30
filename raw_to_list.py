import re
import csv

SYMBOLS = {
    "prereq": "!",
    "coreq": "?",
    "no_credit_after": "^",
    "cannot_after": "*",
    "core": "$"
}

STANDING_MAP = {
    "minimum sophomore standing": "!SOPHOMORE",
    "sophomore standing": "!SOPHOMORE",
    "junior standing": "!JUNIOR",
    "senior standing": "!SENIOR"
}


# ---------------------------------------- #

def normalize_course_list(text, symbol):
    tokens = []

    # split on AND first
    and_parts = re.split(r"\band\b|;", text, flags=re.IGNORECASE)

    for part in and_parts:
        courses = re.findall(r"[A-Z]{2,4}\s?\d{4}", part)
        if not courses:
            continue

        norm = [f"{symbol}{c.replace(' ', '')}" for c in courses]

        # if OR appears inside this AND-part, group it
        if re.search(r"\bor\b", part, re.IGNORECASE) and len(norm) > 1:
            tokens.append("(" + ",".join(norm) + ")")
        else:
            tokens.extend(norm)

    return tokens


def extract_core(text):
    match = re.search(r"Catamount Core:\s*([A-Z0-9, ]+)", text)
    if not match:
        return []
    cores = match.group(1).replace(" ", "").split(",")
    return [f"${c}" for c in cores]


def normalize_requirements(block):
    tokens = []

    lower = block.lower()

    # Standing
    for phrase, code in STANDING_MAP.items():
        if phrase in lower:
            tokens.append(code)

    # Instructor permission
    if "instructor permission" in lower:
        tokens.append("!INSTRUCTOR")

    # Prerequisites
    if "prerequisite" in lower:
        prereq_text = block.split("Prerequisite")[-1]
        tokens += normalize_course_list(prereq_text, SYMBOLS["prereq"])

    # Corequisites
    if "co-requisite" in lower:
        coreq_text = block.split("Co-requisite")[-1]
        tokens += normalize_course_list(coreq_text, SYMBOLS["coreq"])

    # No credit after
    if "no credit if taken after" in lower or "credit not awarded after" in lower:
        tokens += normalize_course_list(block, SYMBOLS["no_credit_after"])

    # Catamount Core
    tokens += extract_core(block)

    return "|".join(sorted(set(tokens)))


def parse_course(block):
    code = re.search(r"[A-Z]{2,4}\s\d{4}", block).group().replace(" ", "")

    name = re.search(r"\.\s(.+?)\.\s\d", block).group(1)

    raw_credits = re.search(r"(\d+(-\d+)?)\sCredits?", block).group(1)
    credits = raw_credits.split('-')[-1]

    parts = block.split("\n\n")
    if len(parts) > 1:
        desc = parts[1].replace("View Course Directory.", "").strip().replace('"', "'")
    else:
        desc = ""

    courses = normalize_requirements(block)
    return [code, name, credits, courses, desc]


def parse_catalog(text, outfile):
    blocks = re.split(r"\n(?=[A-Z]{2,4}\s\d{4}\.)", text.strip())

    with open(outfile, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["Course Code", "Name", "Credits", "Courses", "Course Description"])

        for block in blocks:
            try:
                writer.writerow(parse_course(block))
            except Exception as e:
                print("Failed to parse block:\n", block[:80], "\n", e)


if __name__ == "__main__":
    with open("raw_catalog.txt") as f:
        raw_text = f.read()

    parse_catalog(raw_text, "ALE.csv")
