// Loads the files and runs the menu for all three members
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "CampusGraph.h"
#include "DepartmentTree.h"
#include "FacilityManager.h"
#include "FileHelp.h"

static const int MENU_MIN = 0;
static const int MENU_MAX = 17;

// Shows the menu
static void displayMenu() {
    std::cout << "\n===== Smart Campus Navigation =====\n"
              << "1. View all facilities\n"
              << "2. Search facility by ID\n"
              << "3. Search facility by name\n"
              << "4. Search facility by category\n"
              << "5. View campus graph\n"
              << "6. Display graph counts and degrees\n"
              << "7. Find reachable buildings (BFS)\n"
              << "8. Find shortest path (BFS)\n"
              << "9. Add department\n"
              << "10. Search department\n"
              << "11. Display department hierarchy\n"
              << "12. Preorder traversal\n"
              << "13. Postorder traversal\n"
              << "14. Level-order traversal\n"
              << "15. Department statistics\n"
              << "16. Facility category report\n"
              << "17. Graph connectivity report\n"
              << "0. Exit\n"
              << "Enter choice: ";
}

// Reads the menu number amd helps to catches bad input
static int readMenuChoice() {
    std::string line;
    if (!std::getline(std::cin, line)) return -2;
    line = trim(line);
    if (line.empty()) {
        std::cout << "Error: please enter a number from " << MENU_MIN << " to " << MENU_MAX << ".\n";
        return -1;
    }
    for (char c : line) {
        if (c < '0' || c > '9') {
            std::cout << "Error: '" << line << "' is not a number. Choose "
                      << MENU_MIN << " to " << MENU_MAX << ".\n";
            return -1;
        }
    }
    if (line.size() > 2 || std::stoi(line) > MENU_MAX) {
        std::cout << "Error: " << line << " is out of range. Choose "
                  << MENU_MIN << " to " << MENU_MAX << ".\n";
        return -1;
    }
    return std::stoi(line);
}

// Reads a name and rejects blanks
static bool readName(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) out = "";
    out = trim(out);
    if (out.empty()) {
        std::cout << "Error: input cannot be blank. Returning to the menu.\n";
        return false;
    }
    return true;
}

// Sends departments.txt to Marvelous's tree
static void loadDepartments(DepartmentTree& tree, const std::string& path, const std::string& fileLabel) {
    std::ifstream in(path);
    if (!in) {
        std::cout << "Error: cannot open " << path << ". Treating it as empty.\n";
        std::cout << "Loaded " << fileLabel << ": 0 accepted, 0 rejected\n";
        return;
    }
    int accepted = 0, rejected = 0, lineNumber = 0;
    std::string line;
    while (std::getline(in, line)) {
        lineNumber++;
        std::string t = trim(line);
        if (isSkippableLine(t)) continue;
        std::vector<std::string> f = splitPipe(t);
        std::string reason;
        if (f.size() != 2) {
            reason = "expected 2 fields but found " + std::to_string(f.size());
        } else if (f[0].empty() || f[1].empty()) {
            reason = "empty required field";
        } else if (!tree.loadRecord(f[0], f[1], reason)) {
        } else {
            accepted++;
            continue;
        }
        printWarning(fileLabel, lineNumber, reason);
        rejected++;
    }
    std::cout << "Loaded " << fileLabel << ": " << accepted << " accepted, " << rejected << " rejected\n";
}

// Loads everything so the menu runs
int main(int argc, char* argv[]) {
    std::string dataDir = (argc > 1) ? argv[1] : "data";
    if (!dataDir.empty() && dataDir.back() == '/') dataDir.pop_back();

    CampusGraph campusGraph;
    FacilityManager facilities;
    DepartmentTree departments;

    campusGraph.loadBuildings(dataDir + "/buildings.txt", "buildings.txt");
    campusGraph.loadConnections(dataDir + "/connections.txt", "connections.txt");
    facilities.load(dataDir + "/facilities.txt", "facilities.txt", campusGraph.getBuildings());
    loadDepartments(departments, dataDir + "/departments.txt", "departments.txt");

    while (true) {
        displayMenu();
        int choice = readMenuChoice();
        if (choice == -2) {
            std::cout << "\nInput ended. Goodbye!\n";
            break;
        }
        if (choice == -1) continue;

        std::string name, parent;
        switch (choice) {
            case 1:
                facilities.displayAll();
                break;
            case 2:
                if (readName("Enter facility ID: ", name)) facilities.searchById(name);
                break;
            case 3:
                if (readName("Enter facility name: ", name)) facilities.searchByName(name);
                break;
            case 4:
                if (readName("Enter category: ", name)) facilities.searchByCategory(name);
                break;
            case 5:
                campusGraph.displayAdjacencyList();
                break;
            case 6:
                campusGraph.displayCountsAndDegrees();
                break;
            case 7:
                if (readName("Enter starting building: ", name))
                    campusGraph.displayReachableBuildings(name);
                break;
            case 8:
                if (readName("Enter starting building: ", name) &&
                    readName("Enter destination building: ", parent))
                    campusGraph.displayShortestPath(name, parent);
                break;
            case 9: {
                if (!readName("Enter new department name: ", name)) break;
                bool wasEmpty = departments.isEmpty();
                if (!wasEmpty && !readName("Enter parent department: ", parent)) break;
                std::string reason;
                if (departments.addFromMenu(name, parent, reason)) {
                    std::cout << "Added " << name
                              << (wasEmpty ? " as the root department." : " under " + parent + ".")
                              << " (memory only; departments.txt is not changed)\n";
                } else {
                    std::cout << "Error: could not add department: " << reason << ".\n";
                }
                break;
            }
            case 10:
                if (readName("Enter department name: ", name)) departments.searchAndDisplay(name);
                break;
            case 11:
                departments.displayHierarchy();
                break;
            case 12:
                departments.displayPreorder();
                break;
            case 13:
                departments.displayPostorder();
                break;
            case 14:
                departments.displayLevelOrder();
                break;
            case 15:
                departments.displayStatistics();
                break;
            case 16:
                facilities.displayCategoryReport();
                break;
            case 17:
                campusGraph.displayConnectivityReport();
                break;
            case 0:
                std::cout << "Goodbye!\n";
                return 0;
        }
    }
    return 0;
}
