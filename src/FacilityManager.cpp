//Loads and searches facilities

#include "FacilityManager.h"
#include "FileHelp.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>

static const size_t FACILITY_FIELDS = 4;

// Checks the ID looks like F001

bool FacilityManager::isValidIdFormat(const std::string& id) {
    if (id.size() != 4 || id[0] != 'F') return false;
    for (size_t i = 1; i < id.size(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(id[i]))) return false;
    }
    return true;
}

// Shows load results and hash table stats

void FacilityManager::printSummary(const std::string& fileLabel,
                                   int accepted, int rejected) const {
    std::cout << "Loaded " << fileLabel << ": " << accepted << " accepted, "
              << rejected << " rejected | Hash table capacity: "
              << idTable.getCapacity() << ", entries: " << idTable.getSize()
              << ", collisions: " << idTable.getCollisions() << "\n";
}

//Reads the file and keeps the good lines
void FacilityManager::load(const std::string& path, const std::string& fileLabel,
                           const std::vector<std::string>& buildings) {
    std::ifstream in(path);
    if (!in) {
        std::cout << "Error: cannot open " << path << ". Treating it as empty.\n";
        printSummary(fileLabel, 0, 0);
        return;
    }

  int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;
    std::string line;

    while (std::getline(in, line)) {
        lineNumber++;
        std::string t = trim(line);
        if (isSkippableLine(t)) continue;

        std::vector<std::string> f = splitPipe(t);
        std::string reason;

        if (f.size() != FACILITY_FIELDS) {
            reason = "expected 4 fields but found " + std::to_string(f.size());
        } else if (f[0].empty() || f[1].empty() || f[2].empty() || f[3].empty()) {
            reason = "empty required field";
        } else if (!isValidIdFormat(toUpperStr(f[0]))) {
            reason = "invalid facility ID format '" + f[0] + "'";
        } else if (idTable.find(f[0]) != -1) {
            reason = "duplicate facility ID '" + toUpperStr(f[0]) + "'";
        }
// Building input sees if its in Mike's list 
        
        std::string officialBuilding;
        if (reason.empty()) {
            for (const std::string& b : buildings) {
                if (equalsIgnoreCase(b, f[2])) { officialBuilding = b; break; }
            }
            if (officialBuilding.empty()) {
                reason = "unknown building '" + f[2] + "'";
            }
        }
// Bad line: give an error and skip
if (!reason.empty()) {
            printWarning(fileLabel, lineNumber, reason);
            rejected++;
            continue;
        }

        Facility fac{toUpperStr(f[0]), f[1], officialBuilding, f[3]};
        idTable.insert(fac.id, static_cast<int>(facilities.size()));
        facilities.push_back(fac);
        accepted++;
    }

    printSummary(fileLabel, accepted, rejected);
}

// Prints one facility
void FacilityManager::printFacility(const Facility& f) const {
    std::cout << f.id << " | " << f.name << " | " << f.building
              << " | " << f.category << "\n";
}

//Prints all facilities
void FacilityManager::displayAll() const {
    if (facilities.empty()) {
        std::cout << "No facilities are available.\nTotal facilities: 0\n";
        return;
    }

std::cout << "\n=== All Facilities ===\n";
    std::cout << "ID | Name | Building | Category\n";
    for (const Facility& f : facilities) {
        printFacility(f);
    }
    std::cout << "Total facilities: " << facilities.size() << "\n";
}

// Finds a facility by ID by using the hash table
void FacilityManager::searchById(const std::string& input) const {
    std::string id = toUpperStr(trim(input));

    if (!isValidIdFormat(id)) {
        std::cout << "Invalid ID format: '" << trim(input)
                  << "'. IDs look like F001 (F followed by 3 digits).\n";
        return;
    }

    int index = idTable.find(id);
    if (index == -1) {
        std::cout << "Facility not found: " << id << "\n";
        return;
    }

    std::cout << "Facility found:\n";
    printFacility(facilities[index]);
}

// Finds facilities by name and ignores capitals
void FacilityManager::searchByName(const std::string& input) const {
    std::string target = trim(input);
    int matches = 0;
    for (const Facility& f : facilities) {
        if (equalsIgnoreCase(f.name, target)) {
            printFacility(f);
            matches++;
        }
    }
    if (matches == 0) {
        std::cout << "No facilities found with name '" << target << "'.\n";
    }
    std::cout << "Matches: " << matches << "\n";
}

// Finds facilities by category and ignores capitals
void FacilityManager::searchByCategory(const std::string& input) const {
    std::string target = trim(input);
    int matches = 0;
    for (const Facility& f : facilities) {
        if (equalsIgnoreCase(f.category, target)) {
            printFacility(f);
            matches++;
        }
    }
    if (matches == 0) {
        std::cout << "No facilities found in category '" << target << "'.\n";
    }
    std::cout << "Matches: " << matches << "\n";
}

// Counts each category and shows the percent
void FacilityManager::displayCategoryReport() const {
    std::cout << "\n=== Facility Category Report ===\n";
    // No facilities: show 0, don't divide
    if (facilities.empty()) {
        std::cout << "No facilities are available.\nTotal: 0\n";
        return;
    }

    std::vector<std::string> categories;
    std::vector<int> counts;
    for (const Facility& f : facilities) {
        bool found = false;
        for (size_t i = 0; i < categories.size(); i++) {
            if (equalsIgnoreCase(categories[i], f.category)) {
                counts[i]++;
                found = true;
                break;
            }
        }
        if (!found) {
            categories.push_back(f.category);
            counts.push_back(1);
        }
    }

    double total = static_cast<double>(facilities.size());
    std::cout << std::fixed << std::setprecision(1);
    std::cout << std::left << std::setw(28) << "Category" << std::setw(8) << "Count" << "Percentage\n";
    for (size_t i = 0; i < categories.size(); i++) {
        std::cout << std::setw(28) << categories[i] << std::setw(8) << counts[i]
                  << (counts[i] * 100.0 / total) << "%\n";
    }
    std::cout << std::setw(28) << "Total" << std::setw(8) << facilities.size() << "100.0%\n";
    std::cout.unsetf(std::ios::fixed | std::ios::left);
    std::cout << std::setprecision(6);
}
