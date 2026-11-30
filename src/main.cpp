// Purpose: Coordinates dataset loading and the Smart Campus menu interface.
// Author: Uriel Trejo
#include "CampusGraph.h"
#include "DataLoader.h"
#include "DepartmentTree.h"
#include "FacilityHashTable.h"
#include "Utilities.h"
#include <iomanip>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

//Removes whitespace at beginning and end of string.
static string trimInput(const string& text) {
    size_t first = text.find_first_not_of(" \t\n\r");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\n\r");
    return text.substr(first, last - first + 1);
}

//Displays menu with choices to choose from.
void displayMenu() {
    cout << endl;
    cout << "Smart Campus Menu:" << endl;
    cout << "1. View all facilities\n";
    cout << "2. Search facility by ID\n";
    cout << "3. Search facility by name\n";
    cout << "4. Search facility by category\n";
    cout << "5. View campus graph\n";
    cout << "6. Display graph counts and degrees\n";
    cout << "7. Find reachable buildings (BFS)\n";
    cout << "8. Find shortest path (BFS)\n";
    cout << "9. Add department\n";
    cout << "10. Search department\n";
    cout << "11. Display department hierarchy\n";
    cout << "12. Preorder traversal\n";
    cout << "13. Postorder traversal\n";
    cout << "14. Level-order traversal\n";
    cout << "15. Department statistics\n";
    cout << "16. Facility category report\n";
    cout << "17. Graph connectivity report\n";
    cout << "18. Exit\n";
    cout << "Choose an option: ";
}

//Reads user input for menu option and validates it. Returns true if valid, otherwise false.
bool readMenuOption(int& option) {
    string line;
    if (!getline(cin, line)) return false;
    stringstream input(line);
    char extra;
    if (!(input >> option) || (input >> extra) || option < 0 || option > 18) {
        cout << "Error: Invalid input. Enter a number between 0 and 18." << endl;
        option = -1;
    }
    return true;
}

//This prompts user for a name input, then trims whitespace and checks if it's empty. Returns true if valid, otherwise false.
bool promptName(const string& prompt, string& name) {
    cout << prompt;
    if (!getline(cin, name)) return false;
    name = trimInput(name);
    if (name.empty()) {
        cout << "Error: Name cannot be empty." << endl;
        return false;
    }
    return true;
}

void displayFacility(const Facility& facility) {
    cout << facility.id << " | " << facility.name << " | " << facility.building << " | " << facility.category << endl;
}

void searchFacilities(const vector<Facility>& facilities,
                      const string& query,
                      bool searchByName) {
    const string key = util::normalized(query);
    size_t matches = 0;

    for (const Facility& facility : facilities) {
        const string& field = searchByName ? facility.name : facility.category;
        if (util::normalized(field) == key) {
            displayFacility(facility);
            ++matches;
        }
    }

    if (matches == 0) {
        cout << "No facilities found matching "
             << (searchByName ? "name: " : "category: ")
             << trimInput(query) << endl;
    }
    cout << "Matching facilities: " << matches << endl;
}

void displayFacilityCategoryReport(const vector<Facility>& facilities) {
    if (facilities.empty()) {
        cout << "No facilities are available." << endl;
        cout << "Total facilities: 0" << endl;
        return;
    }

    struct CategoryCount {
        string displayName;
        size_t count;
    };

    vector<CategoryCount> categories;
    for (const Facility& facility : facilities) {
        const string key = util::normalized(facility.category);
        size_t index = 0;
        while (index < categories.size() &&
               util::normalized(categories[index].displayName) != key) {
            ++index;
        }

        if (index == categories.size()) {
            CategoryCount category = {facility.category, 1};
            categories.push_back(category);
        } else {
            ++categories[index].count;
        }
    }

    const ios::fmtflags originalFlags = cout.flags();
    const streamsize originalPrecision = cout.precision();
    cout << "Category | Count | Percentage" << endl;
    cout << fixed << setprecision(1);
    for (const CategoryCount& category : categories) {
        const double percentage =
            100.0 * static_cast<double>(category.count) /
            static_cast<double>(facilities.size());
        cout << category.displayName << " | " << category.count
             << " | " << percentage << "%" << endl;
    }
    cout.flags(originalFlags);
    cout.precision(originalPrecision);
    cout << "Total facilities: " << facilities.size() << endl;
}

int main(int argc, char* argv[]) {
    string dataDirectory = "data";
    if (argc > 1) {
        dataDirectory = argv[1];
    }

    CampusData data = loadCampusData(dataDirectory);
    writeLoadReport(data, cout);

    CampusGraph graph;
    for (const BuildingRecord& building : data.buildings) {
        graph.addBuilding(building.name);
    }
    for (const ConnectionRecord& connection : data.connections) {
        graph.addConnection(connection.buildingA, connection.buildingB);
    }

    DepartmentTree departments;
    for (const DepartmentRecord& department : data.departments) {
        string error;
        string parentName = department.parent;
        if (parentName.empty()) {
            parentName = "None";
        }
        if (!departments.addDepartment(department.name, parentName, error)) {
            cout << "Error adding department: " << error << endl;
        }
    }

    int option;
    string name;
    while (true) {
        displayMenu();
        if (!readMenuOption(option)) break;

        cout << endl;

        if (option == 0 || option == 18) {
            cout << "Exiting program." << endl;
            break;
        }

        if (option == -1) continue;

        if (option == 1) {
            if (data.facilities.empty()) {
                cout << "No facilities are loaded." << endl;
            }else {
                for (const Facility& facility : data.facilities) {
                        displayFacility(facility);
                }
            }
            cout << "Total facilities: " << data.facilities.size() << endl;
        }
        else if (option == 2) {
            cout << "Enter facility ID: ";
            if (!getline(cin, name)) break;
            string id = FacilityHashTable::normalizeId(name);
            if (!FacilityHashTable :: isValidId(id)) {
                cout << "Invalid ID. Use F followed by exactly three digits." << endl;
            } else {
                const Facility* facility = data.facilityById.find(id);
                if (facility == nullptr) {
                    cout << "Facility not found: " << id << endl;
                } else {
                    displayFacility(*facility);
                }
            }
        }
        else if (option == 3 || option == 4) {
            const bool searchByName = option == 3;
            if (promptName(searchByName ? "Enter facility name: "
                                        : "Enter facility category: ",
                           name)) {
                searchFacilities(data.facilities, name, searchByName);
            }
        }
        else if (option == 5) {
            graph.display();
        }
        else if (option == 6) {
            graph.displayStats();
        }
        else if (option == 7) {
            if (promptName("Enter starting building: ", name)) {
                graph.bfs(name);
            }
        }
        else if (option == 8) {
            string destination;
            if (promptName("Enter starting building: ", name) &&
                promptName("Enter destination building: ", destination)) {
                graph.shortestPath(name, destination);
            }
        }
        else if (option == 9) {
            if (promptName("Enter department name: ",name )) {
                string parentName = "None";
                
                if (!departments.isEmpty()) {
                    if (!promptName("Enter parent department: ", parentName)) {
                        continue;
                    }
                }
                string error;
                if (departments.addDepartment(name, parentName, error)) {
                    cout << "Department added successfully." << endl;
                } else {
                    cout << "Error: " << error << endl;
                }
            }
        }
        else if (option == 10) {
            if (promptName("Enter department name: ", name)) {
                departments.searchDepartment(name);
            }
        }
        else if (option == 11) {
            departments.displayHierarchy();
        }
        else if (option == 12) {
            departments.runPreorder();
        }
        else if (option == 13) {
            departments.runPostorder();
        }
        else if (option == 14) {
            departments.runLevelOrder();
        }
        else if (option == 15) {
            departments.displayStatistics();
        }
        else if (option == 16) {
            displayFacilityCategoryReport(data.facilities);
        }
        else if (option == 17) {
            graph.connectivityReport();
        }
        else {
            cout << "This menu option has not been implemented yet." << endl;
        }
    }
    return 0;
}
